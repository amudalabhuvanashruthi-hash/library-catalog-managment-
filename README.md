# Library Book Catalog and Borrowing System

**Name:** A. Bhuvana Shruthi
**Roll No:** 26011cseai0012
**Section:** A5

## What the project does
A menu-driven C program to manage a library catalog:
- Add books (ID, title, author, category, total and available copies)
- Search by title, author or ID
- Issue a book (available copies decrease)
- Return a book (never goes above total copies)
- Sort by title (A to Z) or availability (most copies first)
- Display all books

Data is kept in memory, so it is cleared when the program exits.

## How to compile and run
    gcc library.c -o library
    ./library

On Windows, run `library.exe`.

## Sample input and output
Menu lines are shortened here.

    Choice: 1
    Book ID: 101
    Title: Let Us C
    Author: Yashavant Kanetkar
    Category: Programming
    Total copies: 2
    Book added.

    Choice: 2
    Search by 1.Title 2.Author 3.ID: 1
    Search text: let
    ID: 101 | Let Us C | Yashavant Kanetkar | Programming | Available: 2/2

    Choice: 3
    Book ID to issue: 101
    Book issued. Copies left: 1

    Choice: 4
    Book ID to return: 101
    Book returned. Copies available: 2
