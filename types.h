#ifndef TYPES_H
#define TYPES_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SIZE 25

// Stores a word's count and filename.
typedef struct sub_node
{
    int word_count;
    char file_name[MAX_SIZE];
    struct sub_node *next_sub_link;
} sub_t;

// Stores a word and links to its file records and the next word.
typedef struct main_node
{
    char word[MAX_SIZE];
    int file_count;
    sub_t *sub_link;
    struct main_node *main_link;
} main_t;

// Represents one bucket in the hash table.
typedef struct hash_table
{
    int index;
    main_t *main_node_link;
} hash_t;

// Doubly linked list node for input filenames.
typedef struct Node
{
    struct Node *prev;
    char file_name[MAX_SIZE];
    struct Node *next;
} Dlist;

// Status values returned by database and file operations.
typedef enum status
{
    e_success,
    e_failure,
    wrong_extension,
    file_empty,
    file_not_present,
    not_overwritten
} Status;

// ANSI color codes for terminal output.
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define RESET   "\033[0m"

#include "functions.h"

#endif