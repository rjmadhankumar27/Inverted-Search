#include "types.h"


// Search the database for the target word and display its entries.
Status search_database(hash_t *arr, int size, char *target)
{
    main_t *temp_main;
    sub_t *temp_sub;

    for (int i = 0; i < size; i++)
    {
        if (arr[i].main_node_link != NULL)
        {
            temp_main = arr[i].main_node_link;

            while (temp_main != NULL)
            {
                if (!strcmp(temp_main->word, target))
                {
                    printf(CYAN "%-8s %-15s %-12s %-12s %-15s\n" RESET,"Index", "Word", "File Count", "File Name", "Word Count");

                    printf(GREEN "%-8d %-15s %-12d " RESET,i, temp_main->word, temp_main->file_count);

                    temp_sub = temp_main->sub_link;

                    for (int i = 0; i < temp_main->file_count; i++)
                    {
                        if (i == 0)
                        {
                            printf(YELLOW "%-12s %-15d\n" RESET,temp_sub->file_name, temp_sub->word_count);
                            temp_sub = temp_sub->next_sub_link;
                            continue;
                        }

                        printf(YELLOW "%37s %-12s %-15d\n" RESET," ", temp_sub->file_name, temp_sub->word_count);
                        temp_sub = temp_sub->next_sub_link;
                    }

                    return e_success;
                }

                temp_main = temp_main->main_link;
            }
        }
    }

    return e_failure;
}