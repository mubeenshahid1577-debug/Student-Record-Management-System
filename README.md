# Student Record Management System

A simple console-based Student Record Management System written in C++. It stores student records in memory and supports adding, viewing, searching, updating, and deleting records, along with basic class statistics.

## Features

- Add a student (roll number, name, marks in 3 subjects)
- View all students
- Search a student by roll number
- Update a student record
- Delete a student record
- Display class average percentage
- Display the top-scoring student
- Automatic calculation of total, percentage, and letter grade (A–F)
- Input validation for marks (0–100) and duplicate roll numbers

## Getting Started

### Prerequisites

- A C++ compiler (e.g. `g++`)

### Build

```bash
g++ -o student_manager Student_Record_Management_System.cpp
```

### Run

```bash
./student_manager
```

On Windows:

```bash
g++ -o student_manager.exe Student_Record_Management_System.cpp
student_manager.exe
```

## Usage

Run the program and choose an option from the menu:

```
1. Add Student
2. View All Students
3. Search Student by Roll Number
4. Update Student Record
5. Delete Student Record
6. Display Class Average
7. Display Top-Scoring Student
8. Exit
```

## Grading Scale

| Percentage | Grade |
|-----------|-------|
| 80 and above | A |
| 70 – 79.99 | B |
| 60 – 69.99 | C |
| 50 – 59.99 | D |
| Below 50 | F |

## License

This project is open source and available under the [MIT License](LICENSE).
