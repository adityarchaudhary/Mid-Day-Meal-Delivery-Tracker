# CA1 Initial Test Results

Build command used:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o meal_tracker
```

Build result: **PASS** (compiled without warnings or errors in the test environment).

| Test | Result | Evidence / observed behaviour |
|---|---|---|
| Create, view, search, summary | PASS | Generated ID 1001; 250 sent and 230 served produced shortfall 20; summary total shortfall was 20. |
| Search for missing ID | PASS | Displayed `No record found for Batch ID 9999.` |
| Invalid date format | PASS | Rejected `26/10/2026` and prompted for DD-MM-YYYY. |
| Meals served greater than meals sent | PASS | Rejected the record when sent = 10 and served = 11. |
| Invalid menu choice | PASS | Choice 9 produced a validation message and the program continued. |
| View with no records | PASS | Displayed `No records are available yet.` |
| Maximum array capacity | PASS | After 100 records, the next creation was refused with `Record storage is full. No new record was added.` |
| Blank school name | PASS | Blank input was rejected and the prompt repeated. |
| Negative / non-numeric quantity | PASS | Negative and non-numeric quantities were rejected and re-prompted. |

## Notes
- These are initial tests run against the current CA1 source in a test environment. Re-run them on the student's own compiler before submission and capture screenshots of the actual terminal output.
- The duplicate-key check is present in the code. Since IDs are automatically generated from a monotonically increasing counter, creating a duplicate through ordinary menu input is not directly possible in this version; explain that the explicit lookup check remains as a defensive safeguard.
- Records are stored only in memory and disappear when the application exits. This is expected in CA1; persistence belongs to CA2.
