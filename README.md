# Inverted Search Project

## Overview

The Inverted Search Project is a command-line application written in C that creates an inverted index for multiple text files. It allows users to search for a word efficiently without scanning every file repeatedly.

The project stores each word along with the list of files in which it appears and the number of occurrences in each file.

---

## Features

- Create an inverted index from multiple text files
- Search for any word
- Display the complete database
- Save the database to a file
- Update the database from a previously saved file
- Avoid duplicate files
- Handle multiple files using linked lists
- Fast searching using hash indexing

---

## Project Structure

```
.
├── main.c
├── create_database.c
├── display_database.c
├── search_database.c
├── save_database.c
├── update_database.c
├── inverted_search.c
├── inverted_search.h
└── Makefile
```

---

### Hash Table

- Size : 27
- Index 0–25 → a-z
- Index 26 → Special characters

Each index points to a Main Node.

### Main Node

Contains

- Word
- File Count
- Link to Sub Node
- Next Main Node

### Sub Node

Contains

- Filename
- Word Count
- Next Sub Node

---

## Working

### Step 1

Read all filenames from command line.

### Step 2

Validate each file.

- File exists
- Not empty
- Not duplicate

### Step 3

Create Database

For every word:

- Calculate hash index.
- If word is new
  - Create Main Node
  - Create Sub Node
- Else
  - Check file
  - Update count

### Step 4

User Menu

```
1. Create Database
2. Display Database
3. Search Database
4. Save Database
5. Update Database
6. Exit
```

---

## Compilation

Using gcc

```bash
gcc *.c -o inverted_search
```

---

## Execution

```bash
./inverted_search file1.txt file2.txt file3.txt
```

Example

```bash
./inverted_search sample1.txt sample2.txt sample3.txt
```

---

## Sample Output

```
------------MENU------------

1.Create Database
2.Display Database
3.Search Database
4.Save Database
5.Update Database
6.Exit

Enter your choice : 1

Database created successfully.

Enter your choice : 2

Index  Word     File Count

19     tree     2

        sample1.txt   3
        sample2.txt   5

22     world    1

        sample3.txt   2
```

---

## Applications

- Search Engines
- Document Indexing
- Library Management
- Digital Archives
- Log File Analysis
- Text Processing
- Information Retrieval Systems

---

## Conclusion

The Inverted Search Project demonstrates the implementation of hashing and linked lists to build an efficient text-searching application. By indexing words only once, searching becomes significantly faster compared to scanning all files repeatedly.