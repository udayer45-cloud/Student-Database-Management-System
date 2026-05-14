# Student Database Management System in C

A console-based student record management system implemented in C
using a singly linked list with file persistence support.

---

## Table of Contents
- [Overview](#overview)
- [Features](#features)
- [Concepts Used](#concepts-used)
- [Project Structure](#project-structure)
- [How It Works](#how-it-works)
- [Compile & Run](#compile--run)
- [Sample Output](#sample-output)
- [Connect](#connect)

---

## Overview
This project manages student records (roll number, name, percentage)
using a dynamically allocated singly linked list. Records are
auto-assigned roll numbers and can be added, deleted, modified,
sorted, reversed, and saved to a file.

---

## Features
- Add student records with auto-assigned roll numbers
- Delete records by roll number or name
- Modify records by roll number, name, or percentage
- Sort records by name or percentage
- Reverse the linked list
- Delete all records at once
- Save records to a `.dat` file
- Save and exit or exit without saving
- Case-insensitive menu input using bitwise OR trick
- Duplicate name/percentage handling with roll number disambiguation

---

## Concepts Used
- Singly Linked List (dynamic memory allocation)
- Structures and typedef in C
- File handling (`fprintf`, `fopen`, `fclose`)
- Pointer to pointer (`**`) for list modification
- Bubble sort on linked list nodes (data swapping)
- String operations (`strcmp`, `strcpy`)
- Bitwise operation for case conversion (`op |= 1 << 5`)

---

## Project Structure
```
student_data_base/
├── header.h       # Structure definition and function declarations
├── student.c      # All function definitions and main()
└── README.md
```

---

## How It Works

### Data Structure
```c
typedef struct stu {
    int rollno;
    char name[30];
    float percentage;
    struct stu *next;
} student;
```

### Menu Operations
| Option | Operation |
|--------|-----------|
| a/A | Add new record |
| d/D | Delete a record |
| s/S | Show all records |
| m/M | Modify a record |
| v/V | Save to file |
| t/T | Sort the list |
| r/R | Reverse the list |
| l/L | Delete all records |
| e/E | Exit (with/without save) |

### Auto Roll Number Assignment
- Roll numbers start from 1 and are assigned automatically
- Gaps in roll numbers are filled when a new record is added

### Case-Insensitive Input
```c
op |= 1 << 5;  // Converts uppercase to lowercase using bitwise OR
```

---

## Compile & Run

```bash
gcc student.c -o student_db
./student_db
```

---

## Sample Output

```
*****STUDENT RECORD MENU*****
a/A :add new record
d/D :delete a record
s/S :show the list
m/M :modify a record
v/V :save
e/E :exit
t/T :sort the list
l/L :delete all the records
r/R :reverse the list

Enter your choice:
a
Enter name and percentage:
Uday 85.5

STUDENT DATA:
-------------
1 Uday 85.500000
```

---

## Connect
- **LinkedIn:** [Uday Kiran](https://www.linkedin.com/in/udaykiran1807)
- **GitHub:** [udayer45-cloud](https://github.com/udayer45-cloud)
