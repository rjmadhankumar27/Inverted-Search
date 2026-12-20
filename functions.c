#include "types.h"

// Display usage instructions for the program.
void print_usage()
{
    separate_line();
    printf(CYAN "To create a database: a.out 'file1.txt' 'file2.txt' ...\n" RESET);
    printf(CYAN "To update a database: a.out 'source_file_name.txt'\n" RESET);
    printf(CYAN "For other operations: a.out\n" RESET);
    separate_line();
}

// Check whether the file starts and ends with '#'.
Status check_file(FILE *fptr)
{
    rewind(fptr);

    char ch1, ch2;
    fread(&ch1, sizeof(char), 1, fptr);

    fseek(fptr, -2, SEEK_END);
    fread(&ch2, sizeof(char), 1, fptr);

    if (ch1 == '#' && ch2 == '#')
    {
        return e_success;
    }

    return e_failure;
}

// Check whether the filename has a .txt extension.
Status check_file_extension(char *filename)
{
    int len = strlen(filename);

    if (!strcmp(".txt", &filename[len - 4]))
    {
        return e_success;
    }

    return e_failure;
}

// Print a separator line to make console output easier to read.
void separate_line()
{
    for (int i = 0; i < 33; i++)
        printf(MAGENTA "==" RESET);

    printf("\n");
}

// Check whether the file is empty.
Status check_empty(FILE *fptr)
{
    if (ftell(fptr) == 0)
    {
        return file_empty;
    }

    return e_success;
}

// Initialize each hash table entry.
Status create_hash_table(hash_t *arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        arr[i].index = i;
        arr[i].main_node_link = NULL;
    }

    return e_success;
}

// Add a filename to the end of the doubly linked list.
Status insert_at_last(char *str, Dlist **head, Dlist **tail)
{
    Dlist *new = malloc(sizeof(Dlist));
    strcpy(new->file_name, str);
    new->next = NULL;

    if (*head == NULL && *tail == NULL)
    {
        *head = *tail = new;
        new->prev = NULL;
    }
    else
    {
        Dlist *temp = *head;

        while (temp != NULL)
        {
            if (!strcmp(str, temp->file_name))
            {
                printf(YELLOW "%s is already in the list; duplicate ignored.\n" RESET,
                       temp->file_name);
                free(new);
                return e_failure;
            }

            temp = temp->next;
        }

        (*tail)->next = new;
        new->prev = *tail;
        *tail = new;
    }

    return e_success;
}

// Validate input filenames and add valid files to the list.
Status validate_filenames(int argc, char *argv[], Dlist **head, Dlist **tail)
{
    FILE *fptr;

    for (int i = 1; argv[i] != NULL; i++)
    {
        if (check_file_extension(argv[i]) == e_success)
        {
            fptr = fopen(argv[i], "r");

            if (fptr != NULL)
            {
                fseek(fptr, 0, SEEK_END);

                if (check_empty(fptr) != file_empty)
                {
                    fclose(fptr);
                    insert_at_last(argv[i], head, tail);
                }
                else
                {
                    printf(YELLOW "%s is empty.\n" RESET, argv[i]);
                }
            }
            else
            {
                printf(RED "%s does not exist.\n" RESET, argv[i]);
            }
        }
        else
        {
            printf(RED "%s does not have a .txt extension.\n" RESET, argv[i]);
        }
    }

    return e_success;
}