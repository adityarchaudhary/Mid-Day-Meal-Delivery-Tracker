#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <cstring>
#include <limits>
#include <new>
#include <vector>
#include <list>
#include <algorithm>
#include <exception>
#include <stdexcept>
#include <functional>
#include <cstdio>
using namespace std;

const int MAX_RECORDS = 100;
const string FILE_NAME = "meal_batches_ca3.dat";
const string CA2_FILE = "meal_batches.dat";

// CA4: Custom exception types for meaningful error handling.
class TrackerException : public runtime_error {
public:
    explicit TrackerException(const string& message) : runtime_error(message) {}
};
class InvalidInputException : public TrackerException {
public:
    explicit InvalidInputException(const string& message) : TrackerException(message) {}
};
class DuplicateIDException : public TrackerException {
public:
    explicit DuplicateIDException(const string& message) : TrackerException(message) {}
};
class RecordNotFoundException : public TrackerException {
public:
    explicit RecordNotFoundException(const string& message) : TrackerException(message) {}
};
class FileOperationException : public TrackerException {
public:
    explicit FileOperationException(const string& message) : TrackerException(message) {}
};

// CA4: Generic template used to maintain a simple activity/audit log.
template <typename T>
class DailyLog {
private:
    vector<T> entries;
public:
    void addEntry(const T& entry) { entries.push_back(entry); }
    size_t size() const { return entries.size(); }
    bool empty() const { return entries.empty(); }
    typename vector<T>::const_iterator begin() const { return entries.begin(); }
    typename vector<T>::const_iterator end() const { return entries.end(); }
    void display(const string& heading) const {
        cout << "\n===== " << heading << " =====\n";
        if (entries.empty()) { cout << "No activity recorded.\n"; return; }
        for (typename vector<T>::const_iterator it = entries.begin(); it != entries.end(); ++it)
            cout << *it << '\n';
    }
};

bool isValidDate(const string& d);

DailyLog<string> activityLog;

void validateMealData(const string& school,int sent,int served,const string& date) {
    try {
        if (school.empty() || school.size()>=100 || sent<0 || served<0 || served>sent || !isValidDate(date))
            throw InvalidInputException("Invalid batch details. Check school name, meal counts and date.");
    }
    catch (const InvalidInputException&) {
        cerr << "Validation failed; passing the error to the caller.\n";
        throw; // CA4: re-throw the original exception.
    }
}

struct LegacyRecord {
    int batchID;
    char schoolName[100];
    int mealsSent, mealsServed;
    char deliveryDate[11];
};

struct MealBatchRecord {
    int batchID, category;
    char schoolName[100];
    int mealsSent, mealsServed;
    char deliveryDate[11];
};

bool isValidDate(const string& d) {
    if (d.size()!=10 || d[2]!='-' || d[5]!='-') return false;

    for (int i=0; i<10; i++) {
        if (i!=2 && i!=5 && (d[i]<'0' || d[i]>'9'))
            return false;
    }

    int day=(d[0]-'0')*10+(d[1]-'0');
    int month=(d[3]-'0')*10+(d[4]-'0');
    int year=(d[6]-'0')*1000+(d[7]-'0')*100+
             (d[8]-'0')*10+(d[9]-'0');

    if (year<=0 || month<1 || month>12) return false;

    int daysInMonth[] = {
        31,28,31,30,31,30,31,31,30,31,30,31
    };

    bool leapYear=(year%400==0) || (year%4==0 && year%100!=0);
    if (leapYear) daysInMonth[1]=29;

    return day>=1 && day<=daysInMonth[month-1];
}

class MealBatch {
protected:
    int batchID, mealsSent, mealsServed;
    string schoolName, deliveryDate;
    static int nextBatchID;

public:
    MealBatch() : batchID(0), mealsSent(0), mealsServed(0) {}

    MealBatch(string s,int sent,int served,string date)
        : batchID(nextBatchID++), mealsSent(sent),
          mealsServed(served), schoolName(s), deliveryDate(date) {}

    MealBatch(int id,string s,int sent,int served,string date)
        : batchID(id), mealsSent(sent), mealsServed(served),
          schoolName(s), deliveryDate(date) {}

    MealBatch(const MealBatch& b)
        : batchID(b.batchID), mealsSent(b.mealsSent),
          mealsServed(b.mealsServed), schoolName(b.schoolName),
          deliveryDate(b.deliveryDate) {}

    virtual string getCategory() const = 0;
    virtual int getCategoryCode() const = 0;

    virtual void display(ostream& out=cout) const {
        out << "\nBatch ID      : " << batchID
            << "\nCategory      : " << getCategory()
            << "\nSchool        : " << schoolName
            << "\nMeals sent    : " << mealsSent
            << "\nMeals served  : " << mealsServed
            << "\nDelivery date : " << deliveryDate
            << "\nShortfall     : " << getShortfall() << '\n';
    }

    // Required operator overloading
    friend ostream& operator<<(ostream& out,const MealBatch& b) {
        b.display(out);
        return out;
    }

    friend istream& operator>>(istream& in,MealBatch& b) {
        string school,date;
        int sent,served;

        cout << "Enter school name: ";
        if (!getline(in >> ws,school) || school.empty() ||
            school.size()>=100) {
            in.setstate(ios::failbit);
            return in;
        }

        cout << "Enter meals sent: ";
        if (!(in>>sent) || sent<0) {
            in.setstate(ios::failbit);
            return in;
        }

        cout << "Enter meals served: ";
        if (!(in>>served) || served<0 || served>sent) {
            in.setstate(ios::failbit);
            return in;
        }

        cout << "Enter date (DD-MM-YYYY): ";
        if (!(in>>date) || !isValidDate(date)) {
            in.setstate(ios::failbit);
            return in;
        }

        b.schoolName=school;
        b.mealsSent=sent;
        b.mealsServed=served;
        b.deliveryDate=date;
        return in;
    }

    bool operator==(const MealBatch& b) const {
        return batchID==b.batchID;
    }

    bool operator<(const MealBatch& b) const {
        return getShortfall()<b.getShortfall();
    }

    int operator-(int served) const {
        return mealsSent-served;
    }

    // Class-to-basic type conversion
    operator int() const {
        return getShortfall();
    }

  int getShortfall() const {
    return *this - mealsServed;
}

    inline int getBatchID() const { return batchID; }
    inline string getSchoolName() const { return schoolName; }
    inline int getMealsSent() const { return mealsSent; }
    inline int getMealsServed() const { return mealsServed; }
    inline string getDeliveryDate() const { return deliveryDate; }

    void assignGeneratedID() {
        if (batchID==0) batchID=nextBatchID++;
    }

    void updateDetails(string s,int sent,int served,string date) {
        schoolName=s;
        mealsSent=sent;
        mealsServed=served;
        deliveryDate=date;
    }

    static void setNextBatchID(int id) {
        nextBatchID=id;
    }

    virtual ~MealBatch() {}

    friend void printSummary(const vector<MealBatch*>& records);
};

int MealBatch::nextBatchID=1001;

// Derived classes
class Veg : public MealBatch {
public:
    Veg() : MealBatch() {}
    Veg(string s,int a,int b,string d) : MealBatch(s,a,b,d) {}
    Veg(int id,string s,int a,int b,string d)
        : MealBatch(id,s,a,b,d) {}
    Veg(const Veg& v) : MealBatch(v) {}

    string getCategory() const override { return "Veg"; }
    int getCategoryCode() const override { return 1; }

    void display(ostream& out=cout) const override {
        out << "\n[VEGETARIAN BATCH]";
        MealBatch::display(out);
    }

    ~Veg() override {}
};

class Nutrition : public MealBatch {
public:
    Nutrition() : MealBatch() {}
    Nutrition(string s,int a,int b,string d) : MealBatch(s,a,b,d) {}
    Nutrition(int id,string s,int a,int b,string d)
        : MealBatch(id,s,a,b,d) {}
    Nutrition(const Nutrition& n) : MealBatch(n) {}

    string getCategory() const override { return "Nutrition"; }
    int getCategoryCode() const override { return 2; }

    void display(ostream& out=cout) const override {
        out << "\n[NUTRITION BATCH]";
        MealBatch::display(out);
    }

    ~Nutrition() override {}
};

class Festival : public MealBatch {
public:
    Festival() : MealBatch() {}
    Festival(string s,int a,int b,string d) : MealBatch(s,a,b,d) {}
    Festival(int id,string s,int a,int b,string d)
        : MealBatch(id,s,a,b,d) {}
    Festival(const Festival& f) : MealBatch(f) {}

    string getCategory() const override { return "Festival"; }
    int getCategoryCode() const override { return 3; }

    void display(ostream& out=cout) const override {
        out << "\n[FESTIVAL BATCH]";
        MealBatch::display(out);
    }

    ~Festival() override {}
};

// Imported CA2 records retain their original category information
// as "Legacy CA2" because the old file did not store a category.
class LegacyBatch : public MealBatch {
public:
    LegacyBatch(int id,string s,int a,int b,string d)
        : MealBatch(id,s,a,b,d) {}

    string getCategory() const override { return "Legacy CA2"; }
    int getCategoryCode() const override { return 4; }

    void display(ostream& out=cout) const override {
        out << "\n[IMPORTED CA2 BATCH]";
        MealBatch::display(out);
    }

    ~LegacyBatch() override {}
};

// Input helpers
bool parseInteger(const string& s,int& n) {
    istringstream in(s);
    char extra;
    if (!(in>>n)) return false;
    return !(in>>extra);
}

string readText(string prompt) {
    string s;
    while (true) {
        cout << prompt;
        if (!getline(cin,s)) return "";
        if (s.find_first_not_of(" \t\r\n")!=string::npos)
            return s;
        cout << "Input cannot be blank.\n";
    }
}

int readNumber(string prompt) {
    string s;
    int n;
    while (true) {
        cout << prompt;
        if (!getline(cin,s)) return -1;
        if (parseInteger(s,n) && n>=0) return n;
        cout << "Enter a valid non-negative number.\n";
    }
}

string readDate() {
    while (true) {
        string d=readText("Enter date (DD-MM-YYYY): ");
        if (!cin) return "";
        if (isValidDate(d)) return d;
        cout << "Invalid date. Use DD-MM-YYYY.\n";
    }
}

int readMenu() {
    string s;
    int n;

    while (true) {
        cout << "\n===== MID-DAY MEAL DELIVERY TRACKER =====\n"
             << "1. Create batch\n"
             << "2. View all batches\n"
             << "3. Search batch\n"
             << "4. Summary report\n"
             << "5. Read from binary file\n"
             << "6. Update batch\n"
             << "7. Delete batch\n"
             << "8. Sort batches by shortfall\n"
             << "9. Show batches above a shortfall\n"
             << "10. Show activity log\n"
             << "11. Display records using STL list\n"
             << "0. Exit\n"
             << "Enter choice: ";

        if (!getline(cin,s)) return 0;

        if (parseInteger(s,n) && n>=0 && n<=11)
            return n;

        cout << "Invalid choice.\n";
    }
}

// Dynamic object creation
MealBatch* createObject(int category,int id,string s,
                        int sent,int served,string date) {
    if (category==1) return new Veg(id,s,sent,served,date);
    if (category==2) return new Nutrition(id, s, sent, served, date);
    if (category==3) return new Festival(id, s, sent, served, date);
    if (category==4) return new LegacyBatch(id,s,sent,served,date);
    return nullptr;
}

MealBatch* createNewObject(int category) {
    if (category==1) return new Veg();
    if (category==2) return new Nutrition();
    if (category==3) return new Festival();
    return nullptr;
}

MealBatch* findByID(const vector<MealBatch*>& records,int id) {
    vector<MealBatch*>::const_iterator it = find_if(records.begin(), records.end(),
        [id](const MealBatch* p) { return p && p->getBatchID()==id; });
    return it == records.end() ? nullptr : *it;
}

// Convert object to binary record
MealBatchRecord toFileRecord(const MealBatch* p) {
    MealBatchRecord r{};
    r.batchID=p->getBatchID();
    r.category=p->getCategoryCode();

    strncpy(r.schoolName,p->getSchoolName().c_str(),99);
    r.mealsSent=p->getMealsSent();
    r.mealsServed=p->getMealsServed();

    strncpy(r.deliveryDate,p->getDeliveryDate().c_str(),10);
    return r;
}

// Restore object from binary record
MealBatch* fromFileRecord(const MealBatchRecord& r) {
    if (r.batchID<=0 || r.category<1 || r.category>4 ||
        r.schoolName[0]=='\0' || r.mealsSent<0 ||
        r.mealsServed<0 || r.mealsServed>r.mealsSent ||
        !isValidDate(r.deliveryDate))
        return nullptr;

    return createObject(r.category,r.batchID,r.schoolName,
                        r.mealsSent,r.mealsServed,r.deliveryDate);
}

bool saveBatch(const MealBatch& b) {
    ofstream file(FILE_NAME, ios::binary | ios::app);

    if (!file)
        throw FileOperationException("File opening failed.");

    MealBatchRecord r = toFileRecord(&b);
    file.write(reinterpret_cast<const char*>(&r), sizeof(r));

    if (!file)
        throw FileOperationException("File writing failed.");

file.close();

if (!file)
    throw FileOperationException("File closing failed.");

return true;
}
void rewriteFile(const vector<MealBatch*>& records) {
    const string TEMP_FILE=FILE_NAME+".tmp";

    {
        ofstream file(TEMP_FILE,ios::binary|ios::trunc);
        if (!file)
            throw FileOperationException("Unable to create temporary file.");

        for (vector<MealBatch*>::const_iterator it=records.begin();
             it!=records.end(); ++it) {
            MealBatchRecord r=toFileRecord(*it);
            file.write(reinterpret_cast<const char*>(&r),sizeof(r));

            if (!file) {
                file.close();
                remove(TEMP_FILE.c_str());
                throw FileOperationException("File writing error while rewriting records.");
            }
        }

        file.close();
        if (!file) {
            remove(TEMP_FILE.c_str());
            throw FileOperationException("Error closing temporary file.");
        }
    }

    // Replace the original only after the temporary file is complete.
    if (rename(TEMP_FILE.c_str(),FILE_NAME.c_str())!=0) {
        remove(TEMP_FILE.c_str());
        throw FileOperationException("Unable to replace the original data file.");
    }
}

// Load CA3 records
void loadRecords(vector<MealBatch*>& records) {
    ifstream file(FILE_NAME,ios::binary);
    if (!file) return;

    MealBatchRecord r;
    int highest=1000;

    while (file.read(reinterpret_cast<char*>(&r),sizeof(r))) {
        if (records.size()>=MAX_RECORDS) break;

        MealBatch* p=fromFileRecord(r);
        if (!p) continue;

        if (findByID(records,p->getBatchID())) {
            delete p;
            continue;
        }

        records.push_back(p);
        if (r.batchID>highest) highest=r.batchID;
    }

    MealBatch::setNextBatchID(highest+1);
    cout << records.size() << " CA3 record(s) loaded.\n";
}

// Import the original CA2 file without modifying it
void migrateCA2(vector<MealBatch*>& records) {
    ifstream file(CA2_FILE,ios::binary);

    if (!file) {
        cout << "No previous CA2 records found.\n";
        return;
    }

    LegacyRecord old{};
    int highest=1000;

    cout << "Importing previous CA2 records...\n";

    while (file.read(reinterpret_cast<char*>(&old),sizeof(old))) {
        if (records.size()>=MAX_RECORDS) break;

        if (old.batchID<=0 || old.schoolName[0]=='\0' ||
            old.mealsSent<0 || old.mealsServed<0 ||
            old.mealsServed>old.mealsSent ||
            !isValidDate(old.deliveryDate))
            continue;

        if (findByID(records,old.batchID)) continue;

        records.push_back(new LegacyBatch(
            old.batchID,old.schoolName,old.mealsSent,
            old.mealsServed,old.deliveryDate
        ));

        if (old.batchID>highest) highest=old.batchID;
    }

    MealBatch::setNextBatchID(highest+1);

    if (!records.empty()) rewriteFile(records);

    cout << records.size() << " old record(s) imported.\n";
}

// Random access using seekg()
bool readFromFile(int id) {
    ifstream file(FILE_NAME,ios::binary);

    if (!file) {
        cout << "Unable to open binary file.\n";
        return false;
    }

    MealBatchRecord r;
    int index=0;

    while (file.seekg(static_cast<streamoff>(index)*sizeof(r)) &&
           file.read(reinterpret_cast<char*>(&r),sizeof(r))) {
        if (r.batchID==id) {
            MealBatch* p=fromFileRecord(r);

            if (!p) {
                cout << "Invalid file record.\n";
                return false;
            }

            cout << *p;
            delete p;
            return true;
        }
        index++;
    }

    cout << "Batch ID not found in file.\n";
    return false;
}

// Random update using seekp()
bool updateFile(vector<MealBatch*>& records,int id,
                string school,int sent,int served,string date) {
    validateMealData(school,sent,served,date);

    MealBatch* p=findByID(records,id);
    if (!p) throw RecordNotFoundException("Batch ID not found for update.");

    fstream file(FILE_NAME,ios::in|ios::out|ios::binary);

    if (!file) throw FileOperationException("Unable to open binary file for updating.");

    MealBatchRecord r;
    int index=0;
    bool found=false;

    while (file.read(reinterpret_cast<char*>(&r),sizeof(r))) {
        if (r.batchID==id) {
            strncpy(r.schoolName,school.c_str(),99);
            r.schoolName[99]='\0';
            r.mealsSent=sent;
            r.mealsServed=served;
            strncpy(r.deliveryDate,date.c_str(),10);
            r.deliveryDate[10]='\0';

            file.clear();
            file.seekp(static_cast<streamoff>(index)*sizeof(r));
            file.write(reinterpret_cast<char*>(&r),sizeof(r));
            found=static_cast<bool>(file);
            break;
        }
        index++;
    }

    if (!found) throw FileOperationException("The matching record could not be updated in the file.");

    p->updateDetails(school,sent,served,date);
    activityLog.addEntry("Updated batch ID " + to_string(id));
    cout << "Record updated successfully.\n";
    return true;
}

// Create a batch
void createRecord(vector<MealBatch*>& records) {
    if (records.size()>=MAX_RECORDS) {
        cout << "Storage is full.\n";
        return;
    }

    cout << "\n1. Veg\n2. Nutrition\n3. Festival\n";
    int category=readNumber("Select category: ");

    if (!cin || category<1 || category>3) {
        cout << "Invalid category.\n";
        return;
    }

    MealBatch* p=nullptr;

    try {
        p=createNewObject(category);
    }
    catch (const bad_alloc&) {
        cout << "Memory allocation failed.\n";
        return;
    }

    if (!p) return;

    p->assignGeneratedID();

    cout << "\nEnter batch details:\n";

    if (!(cin>>*p)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        delete p;
        throw InvalidInputException("Invalid details. Batch was not created.");
    }

    cin.ignore(numeric_limits<streamsize>::max(),'\n');

    if (findByID(records,p->getBatchID())) {
        delete p;
        throw DuplicateIDException("Duplicate Batch ID. Creation cancelled.");
    }

    try {
        validateMealData(p->getSchoolName(),p->getMealsSent(),p->getMealsServed(),p->getDeliveryDate());
        saveBatch(*p);
    }
    catch (...) {
        delete p;
        throw; // CA4: re-throw after releasing the unowned object.
    }

    records.push_back(p);
    activityLog.addEntry("Created batch ID " + to_string(p->getBatchID()));
    cout << "Batch created. ID: " << p->getBatchID() << '\n';
}

void viewAll(const vector<MealBatch*>& records) {
    if (records.empty()) {
        cout << "No records available.\n";
        return;
    }

    for (vector<MealBatch*>::const_iterator it=records.begin(); it!=records.end(); ++it)
        cout << **it << '\n';
}

void searchRecord(const vector<MealBatch*>& records) {
    int id=readNumber("Enter Batch ID: ");
    if (!cin || id<=0) return;

    MealBatch* p=findByID(records,id);

    if (p) cout << *p;
    else throw RecordNotFoundException("Batch ID not found during search.");
}

void printSummary(const vector<MealBatch*>& records) {
    int sent=0,served=0,shortfall=0;

    for (vector<MealBatch*>::const_iterator it=records.begin(); it!=records.end(); ++it) {
        sent += (*it)->mealsSent;
    served += (*it)->mealsServed;
    shortfall += (*it)->getShortfall();
    }

    int batchesWithShortfall = static_cast<int>(count_if(
        records.begin(), records.end(),
        [](const MealBatch* p) { return p && p->getShortfall()>0; }));

    cout << "\n===== MEAL DELIVERY SUMMARY =====\n"
         << "Total batches          : " << records.size()
         << "\nMeals sent             : " << sent
         << "\nMeals served           : " << served
         << "\nShortfall              : " << shortfall
         << "\nBatches with shortfall : " << batchesWithShortfall << '\n';
}

// Update with confirmation
void updateRecord(vector<MealBatch*>& records) {
    int id=readNumber("Enter Batch ID to update: ");
    if (!cin || id<=0) return;

    MealBatch* p=findByID(records,id);

    if (!p) throw RecordNotFoundException("Batch ID not found for update.");

    cout << "\nCurrent record:\n" << *p;

    string confirm;
    cout << "Continue with update (Y/N)? ";
    if (!getline(cin,confirm)) return;

    if (confirm!="Y" && confirm!="y") {
        cout << "Update cancelled.\n";
        return;
    }

    string school=readText("Enter updated school name: ");
    if (!cin || school.size()>=100) return;

    string date=readDate();
    if (!cin) return;

    int sent=readNumber("Enter new meals sent: ");
    if (!cin || sent<0) return;

    int served=readNumber("Enter new meals served: ");
    if (!cin || served<0) return;

    validateMealData(school,sent,served,date);
    updateFile(records,id,school,sent,served,date);
}

// Delete with confirmation and memory cleanup
void deleteRecord(vector<MealBatch*>& records) {
    int id=readNumber("Enter Batch ID to delete: ");
    if (!cin || id<=0) return;

    vector<MealBatch*>::iterator it=find_if(records.begin(),records.end(),
        [id](MealBatch* p) { return p && p->getBatchID()==id; });
    if (it==records.end()) {
        throw RecordNotFoundException("Cannot delete: Batch ID was not found.");
    }

    cout << **it;
    string confirm;
    cout << "Confirm deletion (Y/N): ";
    if (!getline(cin,confirm)) return;
    if (confirm!="Y" && confirm!="y") {
        cout << "Deletion cancelled.\n";
        return;
    }

    MealBatch* removed=*it;

    // Prepare the new list without modifying the original records.
    vector<MealBatch*> updatedRecords=records;
    updatedRecords.erase(updatedRecords.begin()+(it-records.begin()));

    // Rewrite the file first. If this fails, the original list is unchanged.
    rewriteFile(updatedRecords);

    // Commit the deletion only after the file has been rewritten successfully.
    records.swap(updatedRecords);
    delete removed;

    activityLog.addEntry("Deleted batch ID " + to_string(id));
    cout << "Record deleted successfully.\n";
}

// CA4: Demonstrates the STL list container and its bidirectional iterators.
void displayUsingSTLList(const vector<MealBatch*>& records) {
    list<MealBatch*> batchList(records.begin(), records.end());

    // Sort the list by Batch ID without changing the main vector's order.
    batchList.sort([](const MealBatch* a, const MealBatch* b) {
        return a->getBatchID() < b->getBatchID();
    });

    if (batchList.empty()) {
        cout << "No records available in the STL list.\n";
        return;
    }

    cout << "\n===== BATCHES DISPLAYED USING STL LIST =====\n";
    for (list<MealBatch*>::const_iterator it = batchList.begin();
         it != batchList.end(); ++it) {
        cout << **it << '\n';
    }
}

int main() {
    vector<MealBatch*> records;
    records.reserve(MAX_RECORDS);

    try {
        ifstream check(FILE_NAME.c_str(),ios::binary);
        bool exists=static_cast<bool>(check);
        check.close();
        if (exists) loadRecords(records);
        else migrateCA2(records);

        while (true) {
            int choice=readMenu();
            if (!cin || choice==0) {
                cout << "Exiting Mid-Day Meal Delivery Tracker.\n";
                break;
            }
            try {
                switch (choice) {
                    case 1: createRecord(records); break;
                    case 2: viewAll(records); break;
                    case 3: searchRecord(records); break;
                    case 4: printSummary(records); break;
                    case 5: {
                        int id=readNumber("Enter Batch ID to read: ");
                        if (cin && id>0) readFromFile(id);
                        break;
                    }
                    case 6: updateRecord(records); break;
                    case 7: deleteRecord(records); break;
                    case 8: {
                        sort(records.begin(),records.end(),
                            [](const MealBatch* a,const MealBatch* b) { return *a < *b; });
                        rewriteFile(records);
                        activityLog.addEntry("Sorted batches by shortfall");
                        cout << "Batches sorted by shortfall (lowest first).\n";
                        viewAll(records);
                        break;
                    }
                    case 9: {
                        int threshold=readNumber("Show batches with shortfall greater than: ");
                        vector<MealBatch*>::const_iterator it;
                        bool found=false;
                        for (it=records.begin(); it!=records.end(); ++it) {
                            if ((*it)->getShortfall()>threshold) {
                                cout << **it << '\n';
                                found=true;
                            }
                        }
                        if (!found) cout << "No batches match that shortfall.\n";
                        break;
                    }
                    case 10: activityLog.display("ACTIVITY LOG"); break;
                    case 11: displayUsingSTLList(records); break;
                }
            }
            catch (const RecordNotFoundException& e) {
                cerr << "Record error: " << e.what() << '\n';
            }
            catch (const TrackerException& e) {
                cerr << "Tracker error: " << e.what() << '\n';
            }
            catch (const exception& e) {
                cerr << "Unexpected error: " << e.what() << '\n';
            }
        }
    }
    catch (const exception& e) {
        cerr << "Startup error: " << e.what() << '\n';
    }

    for (vector<MealBatch*>::iterator it=records.begin(); it!=records.end(); ++it) {
        delete *it;
    }
    records.clear();
    cout << "All dynamic memory released.\n";
    return 0;
}
