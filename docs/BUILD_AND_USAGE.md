# Build and Usage Guide

## Requirements

- A C++ compiler such as `g++`.
- A terminal or command prompt.
- The project source file at `src/main.cpp`.

## Compile

From the repository root:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o meal_tracker
```

## Run

macOS/Linux:

```bash
./meal_tracker
```

Windows with MinGW:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o meal_tracker.exe
meal_tracker.exe
```

## Menu reference

| Choice | Description |
|---:|---|
| 1 | Create a new meal batch |
| 2 | View all batches |
| 3 | Search for a batch by ID |
| 4 | Print the summary report |
| 5 | Read a batch from the binary file using its ID |
| 6 | Update a batch |
| 7 | Delete a batch |
| 8 | Sort batches by shortfall |
| 9 | Show batches above a shortfall threshold |
| 10 | Show the activity log |
| 11 | Display records using an STL list |
| 0 | Exit |

## Record validation

- Enter a non-empty school name.
- Enter non-negative values for meals sent and meals served.
- Meals served must not be greater than meals sent.
- Enter a real calendar date in `DD-MM-YYYY` format.

## Data files

The current implementation names its current binary file `meal_batches_ca3.dat` and its older CA2 import file `meal_batches.dat`. The source checks for the current file first; if it is absent, it attempts to migrate records from the CA2 file. Run the program from the intended project directory so the relative data-file paths resolve as expected.

## Troubleshooting

- **Source file not found:** run the compile command from the repository root and confirm `src/main.cpp` exists.
- **Compiler not found:** install a C++ compiler and ensure `g++` is on your PATH.
- **Unexpected data-file location:** remember that the program uses relative file names, which are resolved from the program's working directory.
