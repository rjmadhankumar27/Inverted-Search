#include "types.h"

Status create_new_nodes(hash_t *arr, int index, char *word, char *file_name)
{
    // Create the first word and file records for this bucket.
    main_t *new_main = malloc(sizeof(main_t));
    sub_t *new_sub = malloc(sizeof(sub_t));

    strcpy(new_main->word, word);
    new_main->file_count = 1;
    new_main->sub_link = new_sub;
    new_main->main_link = NULL;

    strcpy(new_sub->file_name, file_name);
    new_sub->word_count = 1;
    new_sub->next_sub_link = NULL;

    arr[index].main_node_link = new_main;

    return e_success;
}

Status create_nodes(hash_t *arr, int index, char *word, char *file_name)
{
    if (arr[index].main_node_link == NULL)
    {
        create_new_nodes(arr, index, word, file_name);
        return e_success;
    }
    else
    {
        main_t *temp_main = arr[index].main_node_link;
        main_t *prev;

        // Find the word or the end of the bucket's word list.
        while (temp_main != NULL)
        {
            if (!strcmp(word, temp_main->word))
            {
                sub_t *prev;
                sub_t *temp_sub = temp_main->sub_link;

                // Update the count if this file already has the word.
                while (temp_sub != NULL)
                {
                    if (!strcmp(file_name, temp_sub->file_name))
                    {
                        temp_sub->word_count++;
                        return e_success;
                    }

                    prev = temp_sub;
                    temp_sub = temp_sub->next_sub_link;
                }

                // Add a file record for this word.
                sub_t *new_sub = malloc(sizeof(sub_t));
                temp_main->file_count++;
                strcpy(new_sub->file_name, file_name);
                new_sub->next_sub_link = NULL;
                new_sub->word_count = 1;
                prev->next_sub_link = new_sub;
                return e_success;
            }

            prev = temp_main;
            temp_main = temp_main->main_link;
        }

        // Add a new word to the end of the bucket's word list.
        main_t *new_main = malloc(sizeof(main_t));
        sub_t *new_sub = malloc(sizeof(sub_t));
        strcpy(new_main->word, word);
        new_main->file_count = 1;
        new_main->main_link = NULL;
        new_main->sub_link = new_sub;
        strcpy(new_sub->file_name, file_name);
        new_sub->next_sub_link = NULL;
        new_sub->word_count = 1;
        prev->main_link = new_main;
        return e_success;
    }
}

Status create_database(Dlist *head, Dlist *tail, hash_t *arr, int size)
{
    Dlist *temp = head;
    FILE *fptr;
    int index;
    char str[150];

    // Read each input file and add its words to the hash table.
    while (temp != NULL)
    {
        fptr = fopen(temp->file_name, "r");

        while (fscanf(fptr, "%s", str) != EOF)
        {
            // Select a bucket based on the word's first character.
            if (str[0] >= 'a' && str[0] <= 'z')
            {
                index = str[0] - 97;
            }
            else if (str[0] >= 'A' && str[0] <= 'Z')
            {
                index = str[0] - 65;
            }
            else
            {
                index = 26;
            }

            create_nodes(arr, index, str, temp->file_name);
        }

        temp = temp->next;
        fclose(fptr);
    }
}