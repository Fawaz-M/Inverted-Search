# Inverted Search Engine | C

## Project Overview

The Inverted Search Engine is a Data Structures project developed using C programming. It creates an inverted index from multiple input text files to enable efficient word searching.

Instead of searching through every file individually, the program maintains an index of words and their corresponding file occurrences.

## Features

- Read and process multiple input text files.
- Extract individual words from input files.
- Create an inverted index for the extracted words.
- Store word occurrences and file information.
- Search for a specific word in the indexed database.
- Display search results.
- Save and retrieve the database using file handling.

## Technologies Used

- **Programming Language:** C
- **Concepts:** Data Structures, Pointers, Dynamic Memory Allocation
- **Data Structures:** Linked Lists
- **File Handling:** File I/O operations
- **Platform:** Linux

## Project Files

| File Name | Description |
|---|---|
| `main.c` | Main program execution |
| `input_from_user.c` | Handles user input |
| `read_datafile.c` | Reads input text files |
| `string_token.c` | Extracts words from input |
| `create_database.c` | Creates the inverted database |
| `create_indexlist.c` | Creates index lists |
| `store_word.c` | Stores words in the database |
| `search.c` | Searches for words |
| `display_output.c` | Displays search results |
| `write_databasefile.c` | Writes database information to a file |
| `inverted_search.h` | Header file containing declarations |

## Compilation

Compile the source files using GCC:

```bash
gcc *.c -o inverted_search
```

## Execution

Run the executable:

```bash
./inverted_search
```

## Sample Input Files

The project uses multiple text files as input:

- `file1.txt`
- `file2.txt`
- `file3.txt`

These files contain the words used to create the inverted index.

## Learning Outcomes

- Practical understanding of linked lists.
- Working with pointers and dynamic memory allocation.
- Understanding file handling in C.
- Implementing searching techniques using data structures.
- Developing modular C programs.

## Author

**Mohamed Fawaz**

GitHub: [Fawaz-M](https://github.com/Fawaz-M)

---

*Developed as part of Data Structures learning and implementation in C.*
