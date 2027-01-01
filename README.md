# Inverted Search – C DSA Project

## Overview
This project builds an inverted index for text files. Instead of mapping each file to its words, it maps each word to the files in which it occurs and the number of occurrences in each file.

## Data structures
- Hash table with 27 buckets: `a` through `z`, plus one bucket for non-alphabetic starting characters.
- Main linked-list node: one unique normalized word and the number of files containing it.
- Sub linked-list node: file name and occurrence count for that word in that file.

Words are converted to lowercase. A word is a consecutive sequence of letters, digits, or underscores. Punctuation and whitespace separate words. File names in backup records must not contain whitespace.

## Files
- `main.c` – menu and program entry point
- `inverted_search.h` – structures and function declarations
- `create_database.c` – hash function, tokenization, indexing and file validation
- `search.c` – word search
- `display.c` – display the complete index
- `save_load.c` – save/load backup and free allocated memory
- `sample_files/` – sample input text files
- `Makefile` – build rules

## Compile (macOS / Linux)
Using Make:
```sh
make
```
Or compile directly:
```sh
gcc -Wall -Wextra -Werror -std=c11 -g main.c create_database.c search.c display.c save_load.c -o inverted_search
```
On macOS, `clang` can be used instead of `gcc`:
```sh
clang -Wall -Wextra -Werror -std=c11 -g main.c create_database.c search.c display.c save_load.c -o inverted_search
```

## Run
From the project directory:
```sh
./inverted_search sample_files/file1.txt sample_files/file2.txt sample_files/file3.txt
```
Choose menu option `1` to create the index. Then use options `2` to display, `3` to search, `4` to update the index by adding another source file, `5` to save the database, and `6` to exit. The menu intentionally contains only these six operations.

For the default backup filename, enter `-` when prompted. Otherwise enter a filename such as `my_index.db`.

## Example session
```text
$ ./inverted_search sample_files/file1.txt sample_files/file2.txt sample_files/file3.txt
3 startup file(s) supplied. Choose option 1 to index them.

========== INVERTED SEARCH MENU ==========
1. Create database
2. Display database
3. Search
4. Update database
5. Save database
6. Exit
Enter choice: 1
Indexed: sample_files/file1.txt
Indexed: sample_files/file2.txt
Indexed: sample_files/file3.txt
Successfully indexed 3 file(s).

Enter choice: 3
Enter word to search: c
Word: c
Files found: 2
File name                      Word count
sample_files/file2.txt         1
sample_files/file1.txt         2

Enter choice: 6
Exiting inverted search.
```

## Notes / limitations
- Run the program from the project directory if using the sample file paths above.
- The same file path cannot be indexed twice in one in-memory database.
- Adding a file updates the current in-memory index. Save again to persist that update.
- Loading a backup replaces the current in-memory database.
- Backup format is a simple whitespace-separated text format; source file names should not contain spaces.
- This is an educational DSA implementation, not a production full-text search engine.
