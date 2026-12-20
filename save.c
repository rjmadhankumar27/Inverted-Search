#include "types.h"

//Saving the contents from hash table to '.txt' file
Status saving(hash_t *arr, int size, char *filename)
{
    // Check that the output filename has the required extension.
    if (check_file_extension(filename) == e_failure)
    {
        return wrong_extension;
    }

    FILE *fptr = fopen(filename, "r");
    if (fptr == NULL)
    {
        return file_not_present;
    }

    fseek(fptr, 0, SEEK_END);

    // Ask before overwriting a file that already contains data.
    if (check_empty(fptr) != file_empty)
    {
        fclose(fptr);
        printf(YELLOW "This file already contains data.\n" RESET);
        printf(YELLOW "Do you want to continue? (y/n): " RESET);

        char ch;
        scanf(" %c", &ch);

        if (ch == 'N' || ch == 'n')
        {
            return not_overwritten;
        }
    }

    fptr = fopen(filename, "w");

    // Write each word and its file information to the output file.
    for (int i = 0; i < size; i++)
    {
        if (arr[i].main_node_link != NULL)
        {
            main_t *main_temp = arr[i].main_node_link;

            while (main_temp != NULL)
            {
                fprintf(fptr, "#");
                fprintf(fptr, "%d,%s,%d", i, main_temp->word, main_temp->file_count);

                sub_t *sub_temp = main_temp->sub_link;

                while (sub_temp != NULL)
                {
                    fprintf(fptr, ",%s,%d", sub_temp->file_name, sub_temp->word_count);
                    sub_temp = sub_temp->next_sub_link;
                }

                fprintf(fptr, "#\n");
                main_temp = main_temp->main_link;
            }
        }
    }

    fclose(fptr);

    return e_success;
}