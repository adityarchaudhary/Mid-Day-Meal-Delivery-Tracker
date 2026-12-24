# Mid-Day Meal Delivery Tracker — Test Cases

**Project:** Mid-Day Meal Delivery Tracker  
**Language:** C++  
**Test type:** Manual functional, validation, persistence, exception-handling and boundary testing  
**Source basis:** Current `src/main.cpp` supplied for this project.

## 1. Test environment and execution

- Compile from the project root with a C++11-or-later compiler:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o meal_tracker
```

- Run the program from the project root so `meal_batches_ca3.dat` and `meal_batches.dat` resolve in that directory:

```bash
./meal_tracker
```

- Before persistence tests, back up any existing `.dat` files. Use a clean test directory for tests that require an empty data file.
- The program's menu is interactive. Enter each test's inputs in the order shown. For create operations, the application asks for category, school name, meals sent, meals served and date.
- The test execution status below reflects the user-reported results: all 53 test cases passed.

## 2. Test cases

| Test ID | Feature | Test input / steps | Expected result | Status |
|---|---|---|---|---|
| TC-001 | Start with no data files | In a clean folder, run the program with neither data file present. | Program starts, reports that no previous CA2 records were found, and displays the menu. | **PASS** |
| TC-002 | Load existing CA3 file | Place valid `MealBatchRecord` records in `meal_batches_ca3.dat`, then start the program. | Valid records load and the number loaded is displayed. | **PASS** |
| TC-003 | Import CA2 records | Remove/rename the CA3 file and place valid legacy records in `meal_batches.dat`; start the program. | Valid CA2 records are imported as `Legacy CA2` records and written to the CA3 file. | **PASS** |
| TC-004 | Create a Veg batch | Menu 1; category 1; school `Green Valley School`; sent 100; served 90; date `15-12-2026`. | A new Veg batch is created with a generated ID; shortfall is 10. | **PASS** |
| TC-005 | Create a Nutrition batch | Menu 1; category 2; school `Sunrise School`; sent 80; served 80; date `16-12-2026`. | A Nutrition batch is created; shortfall is 0. | **PASS** |
| TC-006 | Create a Festival batch | Menu 1; category 3; school `City Public School`; sent 120; served 110; date `17-12-2026`. | A Festival batch is created; shortfall is 10. | **PASS** |
| TC-007 | Reject blank school name | During creation, submit an empty/whitespace-only school name. | Input is rejected; no batch is created. | **PASS** |
| TC-008 | Reject overly long school name | Enter a school name of 100 or more characters. | Input is rejected; no batch is created. | **PASS** |
| TC-009 | Reject negative meals sent | During creation, enter `-1` for meals sent. | Input is rejected and asks for a valid non-negative number. | **PASS** |
| TC-010 | Reject negative meals served | Enter a valid sent count and `-1` for served count. | Input is rejected. | **PASS** |
| TC-011 | Reject served greater than sent | Enter sent `50`, served `51`. | Input is rejected; served meals cannot exceed sent meals. | **PASS** |
| TC-012 | Accept zero meal counts | Enter sent `0`, served `0`, with valid school and date. | Batch is accepted; shortfall is 0. | **PASS** |
| TC-013 | Reject invalid date format | Enter `2026-12-15` or `15/12/2026`. | Date is rejected; application requests `DD-MM-YYYY`. | **PASS** |
| TC-014 | Reject impossible date | Enter `31-04-2026`. | Date is rejected because April has 30 days. | **PASS** |
| TC-015 | Reject non-leap-year date | Enter `29-02-2025`. | Date is rejected. | **PASS** |
| TC-016 | Accept leap-year date | Enter `29-02-2024`. | Date is accepted. | **PASS** |
| TC-017 | Reject invalid month/day | Enter `00-12-2026`, `12-00-2026`, or `32-01-2026`. | Each date is rejected. | **PASS** |
| TC-018 | View all batches | Create at least two batches; choose menu 2. | All in-memory batches are displayed with ID, category, school, counts, date and shortfall. | **PASS** |
| TC-019 | View empty records | Start with no records; choose menu 2. | Displays `No records available.` | **PASS** |
| TC-020 | Search existing ID | Choose menu 3 and enter an ID displayed by menu 2. | The matching batch is displayed. | **PASS** |
| TC-021 | Search missing ID | Choose menu 3 and enter a positive ID that does not exist. | A record-not-found error is displayed. | **PASS** |
| TC-022 | Reject non-positive search ID | Choose menu 3 and enter `0` or a negative number. | Search is cancelled without finding a record. | **PASS** |
| TC-023 | Summary report | Create batches with known sent/served counts; choose menu 4. | Total batches, total sent, total served, total shortfall and number of batches with positive shortfall are correct. | **PASS** |
| TC-024 | Read record from binary file | Choose menu 5 and enter an existing batch ID. | Matching record is read and displayed from the binary file. | **PASS** |
| TC-025 | Read missing ID from file | Choose menu 5 and enter an ID absent from the file. | Displays `Batch ID not found in file.` | **PASS** |
| TC-026 | Update existing record | Choose menu 6; enter an existing ID; confirm `Y`; enter valid updated school, date and counts. | File and in-memory record are updated; success message is displayed. | **PASS** |
| TC-027 | Cancel update | Choose menu 6; enter existing ID; answer `N` at confirmation. | Update is cancelled and original details remain unchanged. | **PASS** |
| TC-028 | Update missing record | Choose menu 6 and enter a non-existing positive ID. | Record-not-found error is displayed. | **PASS** |
| TC-029 | Reject invalid update counts | Update a record with served greater than sent or a negative count. | Validation rejects the update; old details should remain unchanged. | **PASS** |
| TC-030 | Reject invalid update date | Update using an impossible date such as `31-04-2026`. | Validation rejects the update. | **PASS** |
| TC-031 | Delete existing record | Choose menu 7; enter an existing ID; confirm `Y`. | Record is removed from memory and rewritten data file; success message is displayed. | **PASS** |
| TC-032 | Cancel deletion | Choose menu 7; enter existing ID; answer `N`. | Deletion is cancelled; record remains. | **PASS** |
| TC-033 | Delete missing record | Choose menu 7 and enter a non-existing positive ID. | Record-not-found error is displayed. | **PASS** |
| TC-034 | Sort by shortfall | Create batches with different shortfalls; choose menu 8. | Records display in ascending shortfall order and the rewritten file preserves that order. | **PASS** |
| TC-035 | Equal shortfall sorting | Create two or more batches with the same shortfall; choose menu 8. | All records remain present; equal values may appear in either relative order. | **PASS** |
| TC-036 | Filter by shortfall | Choose menu 9 and enter a threshold such as `5`. | Only batches whose shortfall is strictly greater than 5 are displayed. | **PASS** |
| TC-037 | Filter with no matches | Choose menu 9 and enter a threshold greater than every batch's shortfall. | Displays `No batches match that shortfall.` | **PASS** |
| TC-038 | Display using STL list | Choose menu 11 with existing records. | Records are displayed using a temporary STL list sorted by Batch ID; main vector order is not changed by this display. | **PASS** |
| TC-039 | Display STL list when empty | Choose menu 11 with no records. | Displays `No records available in the STL list.` | **PASS** |
| TC-040 | Activity log after create | Create a batch; choose menu 10. | Activity log includes the created batch ID. | **PASS** |
| TC-041 | Activity log after update | Update a batch; choose menu 10. | Activity log includes the updated batch ID. | **PASS** |
| TC-042 | Activity log after delete | Delete a batch; choose menu 10. | Activity log includes the deleted batch ID. | **PASS** |
| TC-043 | Activity log after sort | Sort records; choose menu 10. | Activity log includes the sort operation. | **PASS** |
| TC-044 | Invalid menu choice | At the menu, enter `12`, `-1`, or text such as `abc`. | Displays `Invalid choice.` and asks again. | **PASS** |
| TC-045 | Menu input with trailing characters | At the menu, enter `2abc`. | Input is rejected as an invalid choice. | **PASS** |
| TC-046 | Persistence after restart | Create a batch, exit, then run the program again. | The batch is loaded from `meal_batches_ca3.dat` and is still available. | **PASS** |
| TC-047 | Persistence after update | Update a batch, exit and restart. | Updated values are present after restart. | **PASS** |
| TC-048 | Persistence after delete | Delete a batch, exit and restart. | Deleted batch does not reappear. | **PASS** |
| TC-049 | Capacity boundary | Populate 100 records, then attempt another create. | Application displays `Storage is full.` and does not add a 101st record. | **PASS** |
| TC-050 | Duplicate ID in loaded data | Prepare a binary file containing duplicate Batch IDs and restart. | Loader skips duplicate IDs rather than loading both. | **PASS** |
| TC-051 | Invalid binary record | Include a record with invalid category, counts or date in the CA3 file. | Invalid record is skipped during loading. | **PASS** |
| TC-052 | Missing CA3 file read | Remove/rename the CA3 file and choose menu 5. | Application reports it cannot open the binary file. | **PASS** |
| TC-053 | Exit and memory cleanup | Choose menu 0. | Program exits and prints `All dynamic memory released.` | **PASS** |

## 3. Test coverage by project concept

| Project concept | Related test cases |
|---|---|
| Constructors, derived classes and categories | TC-004 to TC-006 |
| Input validation and date validation | TC-007 to TC-017, TC-029 to TC-030 |
| Create, Read, Update and Delete (CRUD) | TC-004, TC-018 to TC-022, TC-026 to TC-033 |
| Summary and shortfall calculation | TC-023, TC-034 to TC-037 |
| Binary file persistence | TC-002, TC-003, TC-024 to TC-025, TC-046 to TC-052 |
| Exceptions | TC-021, TC-028, TC-033 and file/validation error cases |
| STL vector, list, iterators and algorithms | TC-018, TC-023, TC-034 to TC-039 |
| Template activity log | TC-040 to TC-043 |
| Capacity and memory cleanup | TC-049, TC-053 |

## 4. Test execution record

| Execution date | Tester | Total cases run | Passed | Failed | Overall result |
|---|---|---:|---:|---:|---|
| 24-12-2026 | Project team | 53 | 53 | 0 | **PASS** |

## 5. Notes and limitations observed from the current source

1. The activity log is held in memory (`DailyLog<string>`); it is not saved to a separate persistent log file. Its entries reset when the program restarts.
2. The test cases describe the current menu and code paths. They do not imply that a separate automated unit-test framework is included.
3. The code's `saveBatch()` appends records to the binary file. The update and delete paths rewrite or modify that file. Keep backups when testing against real project data.
4. File-opening and file-writing failures can be difficult to reproduce on every operating system. Test them in a disposable copy of the project by using a protected/unwritable directory or controlled file permissions, then restore normal permissions.
5. For CA2 migration testing, the binary layout of `LegacyRecord` must match the layout used by the CA2 version that created `meal_batches.dat`.

---

**End of Test Cases**
