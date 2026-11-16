# Mid-Day Meal Delivery Tracker — CAP455 CA1

A console-based C++ project for recording mid-day meal delivery batches. This CA1 increment supports in-memory Create and Read operations, automatic Batch IDs, input validation, duplicate-key checking, shortfall calculation, and a summary report.

## Requirements
- A standard C++ compiler (for example, `g++` with C++11 or later)
- Git (for version control)

## Build
From the repository root:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o meal_tracker
```

## Run
macOS/Linux:

```bash
./meal_tracker
```

Windows (MinGW):

```bash
meal_tracker.exe
```

## CA1 features
- `MealBatch` entity class
- Static counter for generated Batch IDs
- Inline getter functions
- Friend summary function
- Array of objects and pointer-to-object search
- `std::string` and explicit `this` pointer usage
- Create, view all, search by ID, summary, and exit
- Basic input validation and duplicate-key check
- In-memory only: records are lost when the program exits

## Repository folders
- `docs/`: proposal, design diagrams, and phase reports
- `src/`: source code
- `data/`: sample data or files added in later phases
- `tests/`: test plan and recorded test evidence

## Academic integrity
This is an individual project. Review, test, and understand all code before submission. Disclose any AI assistance according to faculty instructions and cite sources actually consulted.
