
# SIMPLE LINE EDITOR - HELP GUIDE

## 1. Introduction

Simple Line Editor is a command-line text editor developed using C programming language.

It allows users to insert, delete, display, save, load and search text lines.

## 2. Available Commands

### 1. Insert a Line
- Select option 1.
- Enter the line number.
- Enter the text.
- The new line will be inserted at the specified position.

Example:
Insert "Hello World" at line 1.

### 2. Delete a Line
- Select option 2.
- Enter the line number to delete.
- The selected line will be removed.

### 3. Display Document
- Select option 3.
- All stored lines will be displayed with their line numbers.

### 4. Save Document
- Select option 4.
- All document lines will be saved into document.txt.

### 5. Load Document
- Select option 5.
- Previously saved text will be loaded from document.txt.
- Existing unsaved content will be replaced.

### 6. Search Word
- Select option 6.
- Enter the word or phrase to search.
- The program displays matching lines.

### 7. Exit
- Select option 7.
- The program terminates.

## 3. Compilation Instructions

Compile the program using GCC:

gcc main.c -o editor

Run the program on Windows:

.\editor

## 4. Limitations

- Maximum number of lines: 100.
- Maximum characters per line: 199.
- Search is case-sensitive.
- Only one document file is used: document.txt.

## 5. Technologies Used

- C Programming Language
- GCC Compiler
- VS Code
- File Handling
- String Handling
- Two-Dimensional Character Array
