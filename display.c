#include "types.h"

// Display the database entries in a formatted table.
Status display_database(hash_t *arr, int size)
{
    main_t *temp_main;
    sub_t *temp_sub;

    printf(CYAN "%-8s %-15s %-12s %-12s %-15s\n" RESET,"Index", "Word", "File Count", "File Name", "Word Count");

    for (int i = 0; i < 27; i++)
    {
        if (arr[i].main_node_link != NULL)
        {
            temp_main = arr[i].main_node_link;

            while (temp_main != NULL)
            {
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

                temp_main = temp_main->main_link;
            }
        }
    }
}