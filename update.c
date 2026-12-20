#include "types.h"

//update the contents from '.txt' file to hash table bucket
Status update(hash_t* arr,int size,char* filename)
{
    // Check that the input filename has the required extension
    if(check_file_extension(filename) == e_failure)
    {
        return wrong_extension;
    }

    FILE* fptr = fopen(filename,"r");

    
    fseek(fptr,0,SEEK_END);
    
    // Check that the file contains data and has the expected format.
    if(check_empty(fptr) == file_empty)
    {
        return file_empty;
    }
    
    if(check_file(fptr) == e_failure)
    {
        return e_failure;
    }

    rewind(fptr);

    char str[100];

    fseek(fptr,1,SEEK_CUR);

    // Read each record and rebuild its database entries.
    while(fscanf(fptr,"%[^\n]",str) > 0)
    {
        fseek(fptr,1,SEEK_CUR);
        char *temp;
        temp = strtok(str,"#,");

        int index = atoi(temp);

        main_t* main_temp =  malloc(sizeof(main_t));
        main_temp->main_link = NULL;
        main_temp->sub_link = NULL;
        strcpy(main_temp->word,strtok(NULL,"#,"));
        temp = strtok(NULL,"#,");

        main_temp->file_count =  atoi(temp);

        // Restore the file list and word counts for this word.
        for(int i=0;i<main_temp->file_count;i++)
        {
            sub_t* sub_temp = malloc(sizeof(sub_t));
            sub_temp->next_sub_link = NULL;
            strcpy(sub_temp->file_name,strtok(NULL,"#,"));
            temp = strtok(NULL,"#,"); 
            sub_temp->word_count = atoi(temp);

            if(main_temp->sub_link == NULL)
            {
                main_temp->sub_link = sub_temp;
            }
            else
            {
                sub_t* temp_ptr = main_temp->sub_link;
                
                while(temp_ptr->next_sub_link != NULL)
                {
                    temp_ptr = temp_ptr->next_sub_link;
                }
                temp_ptr->next_sub_link = sub_temp;
            }
            
            
        }
        
        // Add the restored word to its hash table bucket.
        if(arr[index].main_node_link == NULL)
        {
            arr[index].main_node_link = main_temp;
        }
        else
        {
            main_t* temp_ptr = arr[index].main_node_link;

            while(temp_ptr->main_link != NULL)
            {
                temp_ptr = temp_ptr->main_link;
            }
            temp_ptr->main_link = main_temp;
        }
    }
    return e_success;
}