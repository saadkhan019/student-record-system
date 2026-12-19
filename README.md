# Student Record Management System

A console-based student record manager written in C++. It stores student data in memory and saves it to a text file, so records are kept between runs.

**Author:** Saad Ur Rehman
**Company:** Devixo Tech Solution
**Internship:** C++ Developer

---

## Features

- Add a student (ID, name, age, marks)
- View all students
- Search a student by ID
- Update a student's name, age and marks
- Delete a student
- Save records to a file manually
- Automatic load on start-up and automatic save after every change
- Input validation for numbers, age (1-100) and marks (0-100)
- Duplicate ID check when adding a student

## Concepts Used

- `struct` to model a student
- Global array of structures (maximum 100 records)
- Functions for each operation
- File handling with `ifstream` and `ofstream`
- Input validation loops using `cin.fail()`, `cin.clear()` and `cin.ignore()`
- `do-while` loop and `switch` menu

## Data Format

Records are saved in `students.txt`, one student per line:

```
<id> <name> <age> <marks>
```

Example:

```
101 Ali 20 85.5
102 Sara 21 91
```

## Requirements

- A C++ compiler such as g++ (C++11 or later)

## Build and Run

```bash
g++ student_record_system.cpp -o student_record_system
./student_record_system
```

On Windows:

```bash
g++ student_record_system.cpp -o student_record_system.exe
student_record_system.exe
```

## Menu

```
===== STUDENT RECORD MANAGEMENT SYSTEM =====
1. Add Student
2. View Students
3. Search Student
4. Update Student
5. Delete Student
6. Save Records in File
7. Exit
=============================================
```

## Project Structure

| Item | Purpose |
|------|---------|
| `student_record_system.cpp` | Complete source code |
| `students.txt` | Created automatically; stores the records |

## Main Functions

| Function | Description |
|----------|-------------|
| `findStudent(id)` | Looks for an ID in the array |
| `getNumber(msg, min, max)` | Reads a validated integer in a range |
| `getMarks()` | Reads validated marks (0-100) |
| `saveRecords()` | Writes all records to `students.txt` |
| `loadRecords()` | Reads records from `students.txt` at start-up |
| `addStudent()` | Adds a new student |
| `viewStudent()` | Prints all students |
| `searchStudent()` | Finds a student by ID |
| `updateStudent()` | Edits an existing student |
| `deleteStudent()` | Removes a student and shifts the array |
| `showMenu()` | Prints the menu |

## Known Issues and Suggested Fixes

1. **`findStudent` returns `1` instead of `i`.** The comment says it returns the position, but `return 1;` always returns index 1. Because of this, Search, Update and Delete act on the wrong record (or an invalid one). Fix: change `return 1;` to `return i;`. Adding a duplicate ID still works, since it only compares against `-1`.
2. **Names with spaces break the file.** Add accepts full names through `getline`, but the file is read with `>>`, which stops at a space. Use one-word names, or store names with underscores or a delimiter.
3. **Minor:** the error message in `getNumber` is missing spaces ("between1and7"), and `getMarks` returns `float` while marks are stored as `double`.

## Possible Improvements

- Use `std::vector` instead of a fixed array of 100
- Sort students by ID, name or marks
- Add grade calculation and class statistics
- Use a delimiter such as `,` in the file so names can contain spaces

## Author

Saad Ur Rehman, C++ Developer Intern, Devixo Tech Solution
