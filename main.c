#include "types.h"

int main(int argc, char *argv[])
{
    int size = 27;
    hash_t arr[size];

    // Initialize the hash table.
    create_hash_table(arr, 27);

    Dlist *head = NULL;
    Dlist *tail = NULL;

    int flag = 0;
    int indicator = 0;

    // Continue displaying the menu until the user chooses Exit.
    while (flag == 0)
    {
        separate_line();
        printf(MAGENTA"1.Create Database\n2.Display Database\n3.Search Database\n4.Save Database\n5.Update Database\n6.Exit\n"RESET);
        separate_line();

        int option;
        scanf("%d", &option);

        switch (option)
        {
            // Create the database from the provided input files.
            case 1: 
                // Prevent creating the database more than once.
                if (indicator == 1)
                {
                    printf(RED"Creation Failure\n"RESET);
                    printf(YELLOW "The database has already been created or updated already.\n" RESET);
                    continue;
                }
                // Validate filenames and collect valid files.
                validate_filenames(argc, argv, &head, &tail);

                if (head == NULL)
                {
                    printf(RED "No valid files were found.\n" RESET);
                    print_usage();
                    return 0;
                }
                // Build the database using the validated files.
                create_database(head, tail, arr, size);
                printf(GREEN "Database created successfully.\n" RESET);
                indicator = 1;
                break;

            // Display the database after it has been created or updated.
            case 2:
                if (indicator == 0)
                {
                    printf(YELLOW "Create or update the database before displaying it.\n" RESET);
                    continue;
                }

                display_database(arr, size);
                break;

            // Search the database for a user-provided word.
            case 3:
                if (indicator == 0)
                {
                    printf(YELLOW "Create or update the database before searching it.\n" RESET);
                    continue;
                }

                char target[20];
                printf(BLUE "Enter the search term: " RESET);
                scanf("%s", target);

                if (search_database(arr, size, target) == e_failure)
                {
                    printf(RED "The item was not found.\n" RESET);
                    continue;
                }
                else
                {
                    separate_line();
                    printf(GREEN "The item was found.\n" RESET);
                    continue;
                }
                break;

            // Save the database to a file.
            case 4:
                if (indicator == 0)
                {
                    printf(YELLOW "Create the database before saving it.\n" RESET);
                    continue;
                }

                char filename[10];
                printf(BLUE "Enter the filename with a .txt extension: " RESET);
                scanf("%s", filename);

                Status check;
                if ((check = saving(arr, size, filename)) == e_success)
                {
                    printf(GREEN "Database saved successfully.\n" RESET);
                    continue;
                }
                else if (check == file_not_present)
                {
                    printf(RED "The file was not found in the current directory.\n" RESET);
                    continue;
                }
                else if (check == wrong_extension)
                {
                    printf(RED "The file has an incorrect extension.\n" RESET);
                    continue;
                }
                else if(check == not_overwritten)
                {
                    printf(CYAN"File have not been Overwritten\n");
                    continue;
                }
                break;

            // Update the database using the specified input file.
            case 5:
                if (indicator == 1)
                {
                    printf(RED"Updation Failure\n"RESET);
                    printf(YELLOW "The database has already been created or updated already.\n" RESET);
                    continue;
                }

                indicator = 1;
                if (argc != 2)
                {
                    printf(RED "Incorrect number of arguments.\n" RESET);
                    print_usage();
                    return 0;
                }

                if((check = update(arr, size, argv[1])) == e_success)
                {
                    indicator = 1;
                    printf(GREEN "Database saved successfully.\n" RESET);
                    continue;
                } 
                break;

            // Set the loop flag to stop displaying the menu.
            case 6:
                flag = 1;
                break;

            default:
                printf(RED "Invalid option. Please choose an option from 1 to 6.\n" RESET);
                break;
        }
    }

    return 0;
}