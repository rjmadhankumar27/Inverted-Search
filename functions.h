#ifndef FUNCTIONS_H
#define FUNCTIONS_H

// Validate input filenames and build a list of valid files.
Status validate_filenames(int argc, char *argv[], Dlist **head, Dlist **tail);

// Initialize the hash table.
Status create_hash_table(hash_t *arr, int size);

// Create the database from the files in the linked list.
Status create_database(Dlist *head, Dlist *tail, hash_t *arr, int size);

// Display all entries in the database.
Status display_database(hash_t *arr, int size);

// Search the database for a word.
Status search_database(hash_t *arr, int size, char *target);

// Load database entries from a file.
Status update(hash_t *arr, int size, char *filename);

// Save the database to a file.
Status saving(hash_t *arr, int size, char *filename);

// Print a separator line and usage instructions.
void separate_line();
void print_usage();

// Check file format, emptiness, and extension.
Status check_file(FILE *fptr);
Status check_empty(FILE *fptr);
Status check_file_extension(char *filename);

#endif