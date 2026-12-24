# Development History: CA1 to CA4

This document summarizes the incremental development stages of the Mid-Day Meal Delivery Tracker. It describes the project progression and should be read alongside the actual source files and submitted assessment reports.

## CA1 — Basic record management

- Introduced the `MealBatch` entity/class and batch information such as Batch ID, school name, meals sent, meals served, and delivery date.
- Added generated IDs, validation, shortfall calculation, and basic create/view/search operations.
- Used an array of objects and in-memory storage for the initial version.

## CA2 — Constructors and file persistence

- Extended the project with constructors and destructor concepts.
- Added binary file handling using C++ file streams.
- Added loading and record access using file positioning operations such as `seekg()` and `seekp()`.
- The current source contains a migration path that can import records from the older `meal_batches.dat` file when the current data file is absent.

## CA3 — Advanced object-oriented programming

- Added derived batch categories and inheritance.
- Used an abstract base class with pure virtual category functions.
- Used virtual display functions to demonstrate runtime polymorphism.
- Added operator overloading and dynamic allocation of batch objects.
- Continued record persistence and CRUD functionality.

## CA4 — Templates, STL and exception handling

- Added the class template `DailyLog<T>` and instantiated it as `DailyLog<string>` for activity messages.
- Used STL `vector` and `list` containers with iterators.
- Used algorithms including `find_if()`, `count_if()` and `sort()`.
- Added custom exception types for invalid input, duplicate IDs, missing records and file operations.
- Used exception propagation with `throw` and rethrowing with `throw;`.
- Improved update/delete file rewriting by using a temporary file.

## Current implementation notes

The current source file is `src/main.cpp`. Its activity log is held in memory and is displayed during the current execution. The source defines `DailyLog<T>` as a class template; it does not contain a separate `findBest<Iterator, Compare>()` function template. Documentation should be updated if the implementation changes.
