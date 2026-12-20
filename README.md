# Inverted-Search
A menu-driven inverted search engine in C. It indexes words from multiple text files into a hash table and shows which files contain each word and how many times it appears. The database can be saved to a file and loaded back.

## Features

- Builds a database from multiple `.txt` files given on the command line
- Validates files: checks the `.txt` extension, that the file exists and is not empty, and ignores duplicate filenames
- Displays every word with its file count, file names and per-file word count
- Searches for a word and shows the files that contain it
- Saves the database to a `.txt` file, with a confirmation prompt before overwriting existing data
- Updates (reloads) the database from a previously saved file
- Colour-coded terminal output

## Project Structure

```
Inverted Search/
├── main.c        # Menu loop and program flow
├── create.c      # Builds the hash table from the input files
├── display.c     # Prints the database as a table
├── search.c      # Searches the database for a word
├── save.c        # Writes the database to a file
├── update.c      # Rebuilds the database from a saved file
├── functions.c   # File validation, list handling, hash table setup, usage text
├── functions.h   # Function declarations
└── types.h       # Structures, status enum and colour macros
```

## Data Structures

- **Hash table:** 27 buckets. Index 0 to 25 are for words starting with `a` to `z` (case-insensitive), and index 26 is for words starting with any other character.
- **Main node:** stores a word, the number of files it appears in, and a link to its file list.
- **Sub node:** stores a file name and how many times the word appears in that file.
- **Doubly linked list:** holds the valid input file names.

```
Hash table
[0] -> word -> word -> ...
          |
          +-> file1 (count) -> file2 (count) -> ...
[1] -> ...
...
[26] -> (words starting with digits or symbols)
```

## Build and Run

```bash
gcc *.c -o a.out
```

**Create a database from files**
```bash
./a.out file1.txt file2.txt file3.txt
```

**Load a previously saved database**
```bash
./a.out saved.txt
```

Then pick an option from the menu:

```
1.Create Database
2.Display Database
3.Search Database
4.Save Database
5.Update Database
6.Exit
```

## Saved File Format

Each word is stored on one line between `#` markers:

```
#index,word,file_count,file1,count1,file2,count2#
```

Example:

```
#0,apple,2,a.txt,3,b.txt,1#
```

## Sample Output

This is an illustration of the display format:

```
Index    Word            File Count   File Name    Word Count
0        apple           2            a.txt        3
                                      b.txt        1
1        ball            1            a.txt        2
```

## Limitations

- Search is case-sensitive
- Words are split on whitespace only, so punctuation stays attached to words
- File names are limited to 24 characters
- The save file must already exist before saving
- Create and Update can each be used only once per run
