
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <cstring>
#include <limits>
#include <new>
using namespace std;

const int MAX_RECORDS = 100;
const string FILE_NAME = "meal_batches_ca3.dat";
const string CA2_FILE = "meal_batches.dat";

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
    for (int i=0;i<10;i++)
        if (i!=2 && i!=5 && (d[i]<'0' || d[i]>'9')) return false;

    int day=(d[0]-'0')*10+d[1]-'0';
    int month=(d[3]-'0')*10+d[4]-'0';
    int year=(d[6]-'0')*1000+(d[7]-'0')*100+
             (d[8]-'0')*10+d[9]-'0';

    return day>=1 && day<=31 && month>=1 && month<=12 && year>0;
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

    friend void printSummary(MealBatch* records[],int count);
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
             << "0. Exit\n"
             << "Enter choice: ";

        if (!getline(cin,s)) return 0;

        if (parseInteger(s,n) && n>=0 && n<=7)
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

MealBatch* findByID(MealBatch* records[],int count,int id) {
    for (int i=0;i<count;i++)
        if (records[i] && records[i]->getBatchID()==id)
            return records[i];
    return nullptr;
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
    ofstream file(FILE_NAME,ios::binary|ios::app);
    if (!file) {
        cout << "Unable to open file for saving.\n";
        return false;
    }

    MealBatchRecord r=toFileRecord(&b);
    file.write(reinterpret_cast<char*>(&r),sizeof(r));
    return static_cast<bool>(file);
}

void rewriteFile(MealBatch* records[],int count) {
    ofstream file(FILE_NAME,ios::binary|ios::trunc);

    if (!file) {
        cout << "Unable to rewrite binary file.\n";
        return;
    }

    for (int i=0;i<count;i++) {
        MealBatchRecord r=toFileRecord(records[i]);
        file.write(reinterpret_cast<char*>(&r),sizeof(r));

        if (!file) {
            cout << "File writing error.\n";
            return;
        }
    }
}

// Load CA3 records
void loadRecords(MealBatch* records[],int& count) {
    ifstream file(FILE_NAME,ios::binary);
    if (!file) return;

    MealBatchRecord r;
    int highest=1000;

    while (file.read(reinterpret_cast<char*>(&r),sizeof(r))) {
        if (count>=MAX_RECORDS) break;

        MealBatch* p=fromFileRecord(r);
        if (!p) continue;

        if (findByID(records,count,p->getBatchID())) {
            delete p;
            continue;
        }

        records[count++]=p;
        if (r.batchID>highest) highest=r.batchID;
    }

    MealBatch::setNextBatchID(highest+1);
    cout << count << " CA3 record(s) loaded.\n";
}

// Import the original CA2 file without modifying it
void migrateCA2(MealBatch* records[],int& count) {
    ifstream file(CA2_FILE,ios::binary);

    if (!file) {
        cout << "No previous CA2 records found.\n";
        return;
    }

    LegacyRecord old{};
    int highest=1000;

    cout << "Importing previous CA2 records...\n";

    while (file.read(reinterpret_cast<char*>(&old),sizeof(old))) {
        if (count>=MAX_RECORDS) break;

        if (old.batchID<=0 || old.schoolName[0]=='\0' ||
            old.mealsSent<0 || old.mealsServed<0 ||
            old.mealsServed>old.mealsSent ||
            !isValidDate(old.deliveryDate))
            continue;

        if (findByID(records,count,old.batchID)) continue;

        records[count++]=new LegacyBatch(
            old.batchID,old.schoolName,old.mealsSent,
            old.mealsServed,old.deliveryDate
        );

        if (old.batchID>highest) highest=old.batchID;
    }

    MealBatch::setNextBatchID(highest+1);

    if (count>0) rewriteFile(records,count);

    cout << count << " old record(s) imported.\n";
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
bool updateFile(MealBatch* records[],int count,int id,
                string school,int sent,int served,string date) {
    if (served>sent) {
        cout << "Meals served cannot exceed meals sent.\n";
        return false;
    }

    MealBatch* p=findByID(records,count,id);
    if (!p) {
        cout << "Batch ID not found.\n";
        return false;
    }

    fstream file(FILE_NAME,ios::in|ios::out|ios::binary);

    if (!file) {
        cout << "Unable to open file for updating.\n";
        return false;
    }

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

    if (!found) {
        cout << "Update failed.\n";
        return false;
    }

    p->updateDetails(school,sent,served,date);
    cout << "Record updated successfully.\n";
    return true;
}

// Create a batch
void createRecord(MealBatch* records[],int& count) {
    if (count>=MAX_RECORDS) {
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
        cout << "Invalid details. Batch not created.\n";
        delete p;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(),'\n');

    if (findByID(records,count,p->getBatchID())) {
        cout << "Duplicate Batch ID.\n";
        delete p;
        return;
    }

    if (!saveBatch(*p)) {
        cout << "Saving failed.\n";
        delete p;
        return;
    }

    records[count++]=p;
    cout << "Batch created. ID: " << p->getBatchID() << '\n';
}

void viewAll(MealBatch* records[],int count) {
    if (!count) {
        cout << "No records available.\n";
        return;
    }

    for (int i=0;i<count;i++)
        cout << *records[i] << '\n';
}

void searchRecord(MealBatch* records[],int count) {
    int id=readNumber("Enter Batch ID: ");
    if (!cin || id<=0) return;

    MealBatch* p=findByID(records,count,id);

    if (p) cout << *p;
    else cout << "Record not found.\n";
}

void printSummary(MealBatch* records[],int count) {
    int sent=0,served=0,shortfall=0;

    for (int i=0;i<count;i++) {
        sent+=records[i]->mealsSent;
        served+=records[i]->mealsServed;
        shortfall+=static_cast<int>(*records[i]);
    }

    cout << "\n===== MEAL DELIVERY SUMMARY =====\n"
         << "Total batches : " << count
         << "\nMeals sent    : " << sent
         << "\nMeals served  : " << served
         << "\nShortfall     : " << shortfall << '\n';
}

// Update with confirmation
void updateRecord(MealBatch* records[],int count) {
    int id=readNumber("Enter Batch ID to update: ");
    if (!cin || id<=0) return;

    MealBatch* p=findByID(records,count,id);

    if (!p) {
        cout << "Record not found.\n";
        return;
    }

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

    updateFile(records,count,id,school,sent,served,date);
}

// Delete with confirmation and memory cleanup
void deleteRecord(MealBatch* records[],int& count) {
    int id=readNumber("Enter Batch ID to delete: ");
    if (!cin || id<=0) return;

    int index=-1;

    for (int i=0;i<count;i++)
        if (records[i]->getBatchID()==id) {
            index=i;
            break;
        }

    if (index==-1) {
        cout << "Record not found.\n";
        return;
    }

    cout << *records[index];

    string confirm;
    cout << "Confirm deletion (Y/N): ";
    if (!getline(cin,confirm)) return;

    if (confirm!="Y" && confirm!="y") {
        cout << "Deletion cancelled.\n";
        return;
    }

    delete records[index];

    for (int i=index;i<count-1;i++)
        records[i]=records[i+1];

    records[--count]=nullptr;
    rewriteFile(records,count);

    cout << "Record deleted successfully.\n";
}

int main() {
    MealBatch* records[MAX_RECORDS]={};
    int count=0;

    ifstream check(FILE_NAME.c_str(),ios::binary);
    bool exists=static_cast<bool>(check);
    check.close();

    if (exists)
        loadRecords(records,count);
    else
        migrateCA2(records,count);

    while (true) {
        int choice=readMenu();

        if (!cin || choice==0) {
            cout << "Exiting Mid-Day Meal Delivery Tracker.\n";
            break;
        }

        switch (choice) {
            case 1: createRecord(records,count); break;
            case 2: viewAll(records,count); break;
            case 3: searchRecord(records,count); break;
            case 4: printSummary(records,count); break;

            case 5: {
                int id=readNumber("Enter Batch ID to read: ");
                if (cin && id>0) readFromFile(id);
                break;
            }

            case 6: updateRecord(records,count); break;
            case 7: deleteRecord(records,count); break;
        }
    }

    for (int i=0;i<count;i++) {
        delete records[i];
        records[i]=nullptr;
    }

    cout << "All dynamic memory released.\n";
    return 0;
}
