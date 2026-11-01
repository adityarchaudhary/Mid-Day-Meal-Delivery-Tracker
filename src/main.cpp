#include <iostream>
#include <string>
#include <sstream>
#include <limits>
#include <fstream>
#include <cstring>

using namespace std;

const int MAX_RECORDS = 100;
const string FILE_NAME = "meal_batches.dat";

struct MealBatchRecord {
    int batchID;
    char schoolName[100];
    int mealsSent;
    int mealsServed;
    char deliveryDate[11];
};

class MealBatch {
private:
    int batchID;
    string schoolName;
    int mealsSent;
    int mealsServed;
    string deliveryDate;
    static int nextBatchID;

public:

    // Default constructor
    MealBatch()
        : batchID(0),
          schoolName(""),
          mealsSent(0),
          mealsServed(0),
          deliveryDate("") {
    }

    // Parameterized constructor
    MealBatch(const string& school, int sent,
              int served, const string& date)
        : batchID(nextBatchID++),
          schoolName(school),
          mealsSent(sent),
          mealsServed(served),
          deliveryDate(date) {
    }

    // Constructor used when loading records from a file
    MealBatch(int id, const string& school, int sent,
              int served, const string& date)
        : batchID(id),
          schoolName(school),
          mealsSent(sent),
          mealsServed(served),
          deliveryDate(date) {
    }

    // Copy constructor
    MealBatch(const MealBatch& other)
        : batchID(other.batchID),
          schoolName(other.schoolName),
          mealsSent(other.mealsSent),
          mealsServed(other.mealsServed),
          deliveryDate(other.deliveryDate) {
    }

    // Destructor
    ~MealBatch() {
        // No dynamic memory is allocated in this class.
    }

    // Convert object into a binary file record
    MealBatchRecord toFileRecord() const {
        MealBatchRecord record{};

        record.batchID = batchID;

        strncpy(record.schoolName, schoolName.c_str(),
                sizeof(record.schoolName) - 1);

        record.mealsSent = mealsSent;
        record.mealsServed = mealsServed;

        strncpy(record.deliveryDate, deliveryDate.c_str(),
                sizeof(record.deliveryDate) - 1);

        return record;
    }

    // Restore object from a binary file record
    static MealBatch fromFileRecord(const MealBatchRecord& record) {
        return MealBatch(
            record.batchID,
            string(record.schoolName),
            record.mealsSent,
            record.mealsServed,
            string(record.deliveryDate)
        );
    }

    // Restore the next Batch ID after loading saved records
    static void setNextBatchID(int id) {
        nextBatchID = id;
    }

    // Update meal quantities in the object
    void updateMealQuantities(int sent, int served) {
        mealsSent = sent;
        mealsServed = served;
    }

    // Inline getters
    inline int getBatchID() const { return batchID; }
    inline string getSchoolName() const { return schoolName; }
    inline int getMealsSent() const { return mealsSent; }
    inline int getMealsServed() const { return mealsServed; }
    inline string getDeliveryDate() const { return deliveryDate; }
    inline int getShortfall() const { return mealsSent - mealsServed; }

    void display() const {
        cout << "\nBatch ID       : " << batchID
             << "\nSchool name    : " << schoolName
             << "\nMeals sent     : " << mealsSent
             << "\nMeals served   : " << mealsServed
             << "\nDelivery date  : " << deliveryDate
             << "\nShortfall      : " << getShortfall() << " meal(s)\n";
    }

    friend void printSummary(const MealBatch records[], int count);
};

int MealBatch::nextBatchID = 1001;

// Parse an integer without accepting extra characters
bool parseInteger(const string& text, int& value) {
    istringstream input(text);
    char extra;

    if (!(input >> value)) {
        return false;
    }

    if (input >> extra) {
        return false;
    }

    return true;
}

// Read non-empty text
string readNonEmptyText(const string& prompt) {
    string value;

    while (true) {
        cout << prompt;

        if (!getline(cin, value)) {
            return "";
        }

        if (value.find_first_not_of(" \t\r\n") != string::npos) {
            return value;
        }

        cout << "Input cannot be blank. Please try again.\n";
    }
}

// Validate delivery date format
bool isValidDateFormat(const string& date) {
    if (date.size() != 10 || date[2] != '-' || date[5] != '-') {
        return false;
    }

    for (int i = 0; i < 10; ++i) {
        if (i == 2 || i == 5) continue;

        if (date[i] < '0' || date[i] > '9') {
            return false;
        }
    }

    int day = (date[0] - '0') * 10 + (date[1] - '0');
    int month = (date[3] - '0') * 10 + (date[4] - '0');

    int year = (date[6] - '0') * 1000 +
               (date[7] - '0') * 100 +
               (date[8] - '0') * 10 +
               (date[9] - '0');

    return day >= 1 && day <= 31 &&
           month >= 1 && month <= 12 && year >= 1;
}

// Read delivery date
string readDeliveryDate() {
    while (true) {
        string date = readNonEmptyText(
            "Enter delivery date (DD-MM-YYYY): ");

        if (!cin) return "";

        if (isValidDateFormat(date)) return date;

        cout << "Invalid date format. Use DD-MM-YYYY, for example 26-10-2026.\n";
    }
}

// Read a non-negative integer
int readNonNegativeInteger(const string& prompt) {
    string input;
    int value;

    while (true) {
        cout << prompt;

        if (!getline(cin, input)) {
            return -1;
        }

        if (parseInteger(input, value) && value >= 0) {
            return value;
        }

        cout << "Please enter a whole number greater than or equal to 0.\n";
    }
}

// Display menu and read choice
int readMenuChoice() {
    string input;
    int choice;

    while (true) {
        cout << "\n===== MID-DAY MEAL DELIVERY TRACKER =====\n"
             << "1. Create meal batch\n"
             << "2. View all records\n"
             << "3. Search by Batch ID\n"
             << "4. Summary report\n"
             << "5. Read record from binary file\n"
             << "6. Update meal batch\n"
             << "0. Exit\n"
             << "Enter choice: ";

        if (!getline(cin, input)) {
            return 0;
        }

        if (parseInteger(input, choice) && choice >= 0 && choice <= 6) {
            return choice;
        }

        cout << "Invalid menu choice. Enter a number from 0 to 6.\n";
    }
}

// Search for a batch using its ID in the array
MealBatch* findByID(MealBatch records[], int count, int id) {
    for (int i = 0; i < count; ++i) {
        if (records[i].getBatchID() == id) {
            return &records[i];
        }
    }

    return nullptr;
}

// Save one meal batch to the binary file
bool saveBatchToFile(const MealBatch& batch) {
    fstream file(FILE_NAME, ios::out | ios::binary | ios::app);

    if (!file) {
        cout << "Error opening binary file for saving.\n";
        return false;
    }

    MealBatchRecord record = batch.toFileRecord();

    file.write(reinterpret_cast<const char*>(&record),
               sizeof(record));

    if (!file) {
        cout << "Error writing record to binary file.\n";
        return false;
    }

    file.close();
    return true;
}

// Load saved meal batches from the binary file
void loadBatchesFromFile(MealBatch records[], int& count) {
    fstream file(FILE_NAME, ios::in | ios::binary);

    if (!file) {
        cout << "No previous records found. Starting fresh.\n";
        return;
    }

    MealBatchRecord record;
    int highestID = 1000;

    while (file.read(reinterpret_cast<char*>(&record),
                     sizeof(record))) {

        if (count >= MAX_RECORDS) {
            cout << "Maximum record limit reached.\n";
            break;
        }

        if (record.batchID <= 0 ||
            record.schoolName[0] == '\0' ||
            record.mealsSent < 0 ||
            record.mealsServed < 0 ||
            record.mealsServed > record.mealsSent) {
            cout << "Invalid record found. Skipping it.\n";
            continue;
        }

        records[count] = MealBatch::fromFileRecord(record);
        ++count;

        if (record.batchID > highestID) {
            highestID = record.batchID;
        }
    }

    file.close();

    MealBatch::setNextBatchID(highestID + 1);

    cout << count << " record(s) loaded successfully.\n";
}

// Read a specific meal batch using random access
bool readBatchFromFile(int id) {
    fstream file(FILE_NAME, ios::in | ios::binary);

    if (!file) {
        cout << "Unable to open binary file.\n";
        return false;
    }

    MealBatchRecord record;
    int index = 0;

    while (true) {
        file.seekg(index * sizeof(MealBatchRecord), ios::beg);

        if (!file.read(reinterpret_cast<char*>(&record),
                       sizeof(record))) {
            break;
        }

        if (record.batchID == id) {
            MealBatch batch = MealBatch::fromFileRecord(record);

            cout << "\nRecord found in binary file:\n";
            batch.display();

            file.close();
            return true;
        }

        ++index;
    }

    file.close();
    cout << "Batch ID not found in binary file.\n";
    return false;
}

// Update an existing record in the binary file using seekp()
bool updateBatchInFile(MealBatch records[], int count, int id,
                       int newSent, int newServed) {
    if (newServed > newSent) {
        cout << "Meals served cannot exceed meals sent.\n";
        return false;
    }

    fstream file(FILE_NAME, ios::in | ios::out | ios::binary);

    if (!file) {
        cout << "Unable to open binary file for updating.\n";
        return false;
    }

    MealBatchRecord record;
    int index = 0;
    bool found = false;

    while (file.read(reinterpret_cast<char*>(&record),
                     sizeof(record))) {
        if (record.batchID == id) {
            record.mealsSent = newSent;
            record.mealsServed = newServed;

            file.clear();
            file.seekp(
                static_cast<streamoff>(index) *
                sizeof(MealBatchRecord), ios::beg);

            file.write(reinterpret_cast<const char*>(&record),
                       sizeof(record));

            found = static_cast<bool>(file);
            break;
        }

        ++index;
    }

    file.close();

    if (!found) {
        cout << "Batch ID not found or update failed.\n";
        return false;
    }

    MealBatch* batch = findByID(records, count, id);

    if (batch != nullptr) {
        batch->updateMealQuantities(newSent, newServed);
    }

    cout << "Meal batch updated successfully.\n";
    return true;
}

// Create a new meal batch
void createRecord(MealBatch records[], int& count) {
    if (count >= MAX_RECORDS) {
        cout << "Record storage is full. No new record was added.\n";
        return;
    }

    string school = readNonEmptyText("Enter school name: ");
    if (!cin) return;

    if (school.size() >= 100) {
        cout << "School name must be fewer than 100 characters.\n";
        return;
    }

    string date = readDeliveryDate();
    if (!cin) return;

    int sent = readNonNegativeInteger("Enter meals sent: ");
    if (!cin || sent < 0) return;

    int served = readNonNegativeInteger("Enter meals served: ");
    if (!cin || served < 0) return;

    if (served > sent) {
        cout << "Invalid record: meals served cannot exceed meals sent. Record not created.\n";
        return;
    }

    MealBatch candidate(school, sent, served, date);

    if (findByID(records, count, candidate.getBatchID()) != nullptr) {
        cout << "Duplicate Batch ID detected. Record not created.\n";
        return;
    }

    if (!saveBatchToFile(candidate)) {
        cout << "Record was not added.\n";
        return;
    }

    records[count] = candidate;
    ++count;

    cout << "Record created successfully. Generated Batch ID: "
         << candidate.getBatchID() << "\n";
}

// View all records
void viewAllRecords(MealBatch records[], int count) {
    if (count == 0) {
        cout << "No records are available yet.\n";
        return;
    }

    cout << "\n========== ALL MEAL BATCH RECORDS ==========\n";

    for (int i = 0; i < count; ++i) {
        records[i].display();
        cout << "--------------------------------------------\n";
    }
}

// Search for a record in the array
void searchRecord(MealBatch records[], int count) {
    if (count == 0) {
        cout << "No records are available to search.\n";
        return;
    }

    string input;
    int id;

    cout << "Enter Batch ID to search: ";

    if (!getline(cin, input)) return;

    if (!parseInteger(input, id) || id <= 0) {
        cout << "Invalid Batch ID. Enter a positive whole number.\n";
        return;
    }

    MealBatch* found = findByID(records, count, id);

    if (found != nullptr) {
        cout << "Record found:\n";
        found->display();
    } else {
        cout << "No record found for Batch ID " << id << ".\n";
    }
}

// Print summary report
void printSummary(const MealBatch records[], int count) {
    int totalSent = 0;
    int totalServed = 0;
    int totalShortfall = 0;

    for (int i = 0; i < count; ++i) {
        totalSent += records[i].mealsSent;
        totalServed += records[i].mealsServed;
        totalShortfall += records[i].mealsSent - records[i].mealsServed;
    }

    cout << "\n========== MEAL DELIVERY SUMMARY ==========\n"
         << "Number of batches : " << count
         << "\nTotal meals sent  : " << totalSent
         << "\nTotal meals served: " << totalServed
         << "\nTotal shortfall   : " << totalShortfall << " meal(s)\n";
}

// Main function
int main() {
    MealBatch records[MAX_RECORDS];
    int recordCount = 0;

    loadBatchesFromFile(records, recordCount);

    while (true) {
        int choice = readMenuChoice();

        if (!cin || choice == 0) {
            cout << "Exiting Mid-Day Meal Delivery Tracker. Goodbye!\n";
            break;
        }

        switch (choice) {
            case 1:
                createRecord(records, recordCount);
                break;

            case 2:
                viewAllRecords(records, recordCount);
                break;

            case 3:
                searchRecord(records, recordCount);
                break;

            case 4:
                printSummary(records, recordCount);
                break;

            case 5: {
                int id = readNonNegativeInteger(
                    "Enter Batch ID to read: ");

                if (id > 0) {
                    readBatchFromFile(id);
                }
                break;
            }

            case 6: {
                int id = readNonNegativeInteger(
                    "Enter Batch ID to update: ");
                if (!cin || id <= 0) break;

                int sent = readNonNegativeInteger(
                    "Enter new meals sent: ");
                if (!cin || sent < 0) break;

                int served = readNonNegativeInteger(
                    "Enter new meals served: ");
                if (!cin || served < 0) break;

                updateBatchInFile(
                    records, recordCount, id, sent, served);
                break;
            }

            default:
                cout << "Unsupported option.\n";
        }
    }

    return 0;
}
