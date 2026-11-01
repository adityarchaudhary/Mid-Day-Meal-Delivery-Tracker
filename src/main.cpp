#include <iostream>
#include <string>
#include <sstream>
#include <limits>

using namespace std;

const int MAX_RECORDS = 100;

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


    // Inline getters: these short functions are defined inside the class.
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

    // A non-member friend function can access private data for a summary.
    friend void printSummary(const MealBatch records[], int count);
};

int MealBatch::nextBatchID = 1001;

bool parseInteger(const string& text, int& value) {
    istringstream input(text);
    char extra;
    if (!(input >> value)) {
        return false;
    }
    if (input >> extra) {
        return false; // Reject inputs such as "12abc".
    }
    return true;
}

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

bool isValidDateFormat(const string& date) {
    // CA1 checks the DD-MM-YYYY shape and basic day/month ranges.
    if (date.size() != 10 || date[2] != '-' || date[5] != '-') return false;
    for (int i = 0; i < 10; ++i) {
        if (i == 2 || i == 5) continue;
        if (date[i] < '0' || date[i] > '9') return false;
    }
    int day = (date[0] - '0') * 10 + (date[1] - '0');
    int month = (date[3] - '0') * 10 + (date[4] - '0');
    int year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 +
               (date[8] - '0') * 10 + (date[9] - '0');
    return day >= 1 && day <= 31 && month >= 1 && month <= 12 && year >= 1;
}

string readDeliveryDate() {
    while (true) {
        string date = readNonEmptyText("Enter delivery date (DD-MM-YYYY): ");
        if (!cin) return "";
        if (isValidDateFormat(date)) return date;
        cout << "Invalid date format. Use DD-MM-YYYY, for example 26-10-2026.\n";
    }
}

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

int readMenuChoice() {
    string input;
    int choice;
    while (true) {
        cout << "\n===== MID-DAY MEAL DELIVERY TRACKER =====\n"
             << "1. Create meal batch\n"
             << "2. View all records\n"
             << "3. Search by Batch ID\n"
             << "4. Summary report\n"
             << "0. Exit\n"
             << "Enter choice: ";
        if (!getline(cin, input)) {
            return 0;
        }
        if (parseInteger(input, choice) && choice >= 0 && choice <= 4) {
            return choice;
        }
        cout << "Invalid menu choice. Enter a number from 0 to 4.\n";
    }
}

MealBatch* findByID(MealBatch records[], int count, int id) {
    for (int i = 0; i < count; ++i) {
        // Pointer-to-object: return the address of the matching array object.
        if (records[i].getBatchID() == id) {
            return &records[i];
        }
    }
    return nullptr;
}

void createRecord(MealBatch records[], int& count) {
    if (count >= MAX_RECORDS) {
        cout << "Record storage is full. No new record was added.\n";
        return;
    }

    string school = readNonEmptyText("Enter school name: ");
    if (!cin) return;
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

    // Explicit duplicate-key check required by the CA1 specification.
    if (findByID(records, count, candidate.getBatchID()) != nullptr) {
        cout << "Duplicate Batch ID detected. Record not created.\n";
        return;
    }

    records[count] = candidate;
    ++count;
    cout << "Record created successfully. Generated Batch ID: "
         << candidate.getBatchID() << "\n";
}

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

void printSummary(const MealBatch records[], int count) {
    int totalSent = 0;
    int totalServed = 0;
    int totalShortfall = 0;

    for (int i = 0; i < count; ++i) {
        // This friend function can access private data members directly.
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

int main() {
    MealBatch records[MAX_RECORDS];
    int recordCount = 0;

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
            default:
                // readMenuChoice() prevents this branch in normal operation.
                cout << "Unsupported option.\n";
        }
    }
    return 0;
}
