
# C Programming Utility Toolkit

## Project Overview

The C Programming Utility Toolkit is a menu-driven command-line application developed using the C programming language.

It provides multiple utilities in one application and demonstrates fundamental C programming concepts such as functions, arrays, strings, pointers, structures, and file handling.

## Features

### 1. Calculator Utility
- Addition
- Subtraction
- Multiplication
- Division
- Division-by-zero validation

### 2. Array Analyzer
- Accepts an array of integers
- Calculates sum and average
- Finds minimum and maximum values

### 3. String Utility
- Calculates string length
- Reverses a string
- Checks palindrome
- Counts vowels and consonants

### 4. Pointer Utility
- Displays pointer information
- Swaps two numbers using pointers
- Adds two numbers using pointers

### 5. Student Record Manager
- Adds student records
- Displays all student records
- Searches students by roll number
- Deletes student records
- Prevents duplicate roll numbers
- Stores records permanently in a text file

## Technologies Used

- Programming Language: C
- Compiler: GCC
- Code Editor: Visual Studio Code
- Operating System: Windows

## Project Structure

```text
Milestone_01/
│
├── src/
│   ├── main.c
│   ├── calculator.c
│   ├── array_analyzer.c
│   ├── string_utility.c
│   ├── pointer_utility.c
│   ├── student_manager.c
│   └── toolkit.exe
│
├── data/
│   ├── students.txt
│   └── students_backup.txt
│
├── tests/
│
└── README.md
```

## How to Run the Project

### Step 1: Install GCC

Install GCC and configure its PATH environment variable.

### Step 2: Open the project

Open the `src` folder in Visual Studio Code.

### Step 3: Compile

Run the following command in the terminal:

```bash
gcc main.c calculator.c array_analyzer.c string_utility.c pointer_utility.c student_manager.c -Wall -Wextra -Wpedantic -std=c11 -o toolkit.exe
```

### Step 4: Execute

On Windows PowerShell:

```powershell
.\toolkit.exe
```

## Concepts Demonstrated

- Functions
- Arrays
- Strings
- Pointers
- Structures
- File Handling
- Conditional Statements
- Loops
- Input Validation
- Modular Programming

## Learning Outcomes

Through this project, I gained practical experience in:

- Developing menu-driven applications.
- Writing reusable functions.
- Working with arrays, strings and pointers.
- Managing structured student data.
- Reading and writing files in C.
- Debugging and testing a multi-file C application.

## Project Information

**Project:** C Programming Utility Toolkit

**Internship:** CodeLens – Core C & Operating Systems

**Project Level:** Beginner

**Status:** Development and local testing completed.