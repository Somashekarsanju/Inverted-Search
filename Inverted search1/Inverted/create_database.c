#include "main.h"

status create_database(hash_t *hash, S_list *head)
{
    S_list *temp = head;
    char str[100];
    int updated_any = 0;
    if (head == NULL)
    {
        printf("No input files available to create database ❌\n");
        return FAILURE;
    }
    while (temp != NULL)
    {
        // ✅ If file already updated → skip
        if (temp->updated == 1)
        {
            temp = temp->next;
            continue;
        }

        FILE *fptr = fopen(temp->name, "r");
        if (fptr == NULL)
        {
            printf("Unable to open file %s\n", temp->name);
            temp = temp->next;
            continue;
        }

        updated_any = 1; // ✅ Found at least one new file to process

        while (fscanf(fptr, "%s", str) != EOF)
        {
            int index = tolower(str[0]) - 'a';

            if (index < 0 || index > 25)
                index = 27;

            if (hash[index].link == NULL)
            {
                main_t *new_word = malloc(sizeof(main_t));
                sub_t *new_file = malloc(sizeof(sub_t));

                strcpy(new_word->word, str);
                new_word->file_count = 1;
                new_word->m_link = NULL;
                new_word->S_link = new_file;

                strcpy(new_file->file_name, temp->name);
                new_file->word_count = 1;
                new_file->sub_link = NULL;

                hash[index].link = new_word;
            }
            else
            {
                main_t *mw = hash[index].link;
                main_t *prev_mw = NULL;
                int found_word = 0;

                while (mw)
                {
                    if (strcmp(mw->word, str) == 0)
                    {
                        found_word = 1;
                        break;
                    }
                    prev_mw = mw;
                    mw = mw->m_link;
                }

                if (!found_word)
                {
                    main_t *new_word = malloc(sizeof(main_t));
                    sub_t *new_file = malloc(sizeof(sub_t));

                    strcpy(new_word->word, str);
                    new_word->file_count = 1;
                    new_word->m_link = NULL;
                    new_word->S_link = new_file;

                    strcpy(new_file->file_name, temp->name);
                    new_file->word_count = 1;
                    new_file->sub_link = NULL;

                    prev_mw->m_link = new_word;
                }
                else
                {
                    sub_t *sf = mw->S_link;
                    sub_t *prev_sf = NULL;
                    int file_found = 0;

                    while (sf)
                    {
                        if (strcmp(sf->file_name, temp->name) == 0)
                        {
                            file_found = 1;
                            sf->word_count++;
                            break;
                        }
                        prev_sf = sf;
                        sf = sf->sub_link;
                    }

                    if (!file_found)
                    {
                        sub_t *new_file = malloc(sizeof(sub_t));

                        strcpy(new_file->file_name, temp->name);
                        new_file->word_count = 1;
                        new_file->sub_link = NULL;
                        prev_sf->sub_link = new_file;
                        mw->file_count++;
                    }
                }
            }
        }
        fclose(fptr);

        temp->updated = 1; // ✅ Only update after successful insert
        temp = temp->next;
    }

    if (!updated_any)
    {
        printf("\nAll files already updated! ✅\n");
        return FAILURE;
    }

    printf("\nDatabase Created Successfully for New Files! ✅\n");
    db_status = 1;
    return SUCCESS;
}
