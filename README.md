# Course Management System in C

A console-based Course Management System developed in C.

The application allows administrators, teachers, and students to interact with the system through different role-based menus. It demonstrates fundamental C programming concepts including structures, file handling, functions, authentication, CRUD operations, and persistent data storage.

## Features

### Administrator
- Create and manage users
- Add teachers and students
- Modify existing users
- Delete users
- Create courses
- Modify courses
- Delete courses
- Assign teachers to courses

### Teacher
- Create courses
- Modify their own courses
- Delete their own courses
- Add and manage course subjects

### Student
- Enroll in available courses
- Mark completed subjects
- View course progress
- Track completion percentage

## Authentication

The system includes role-based login for:

- Administrator
- Teacher
- Student

Each user has a unique ID, username, password, and role.

## Data Storage

The application uses binary files to store application data:

- `perdorues.dat` – users
- `kurse.dat` – courses
- `regjistrime.dat` – student course registrations

These files are generated automatically while the application is running.

## Concepts Used

This project demonstrates the use of:

- C structures (`struct`)
- Functions
- Arrays
- Strings
- File handling
- Binary file operations
- `fread()` and `fwrite()`
- File modification
- Automatic ID generation
- Role-based access
- CRUD operations
- Progress calculation

## Project Structure

```text
course-management-system-c/
├── main.c
├── README.md
└── .gitignore
```

## Compile and Run

Using GCC:

```bash
gcc main.c -o course_management
```

Run the application:

### Windows

```bash
./course_management.exe
```

### Linux / macOS

```bash
./course_management
```

## Purpose

This project was developed to practice core C programming concepts and build a complete console application using file-based data management and multiple user roles.

## Technologies

- C
- GCC
- File-based data storage
- Git / GitHub

## About this project

This project was created to practice programming
and improve my development skills.
