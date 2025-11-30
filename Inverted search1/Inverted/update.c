#include "main.h"

status update_database(hash_t*hash,const char*file, S_list**head)
{
    FILE *fptr = fopen(file, "r");
    if (fptr == NULL)
    {
        printf("File is not present\n");
        return FAILURE;
    }
    int ch = fgetc(fptr);
    if (ch != '#')
    {
        printf("File is not updated\n");
        fclose(fptr);
        return FAILURE;
    }
    fseek(fptr, -2, SEEK_END);
    ch = fgetc(fptr);
    if (ch != '#')
    {
        printf("File is not updated\n");
        fclose(fptr);
        return FAILURE;
    }
    rewind(fptr);
    char buffer[200];
    while (fgets(buffer, sizeof(buffer), fptr) != NULL)
    {
        if (buffer[0] != '#')
            continue;

        char *token = strtok(buffer, ";");
        int index = atoi(token + 1);

        token = strtok(NULL, ";");
        char word[50];
        strcpy(word, token);

        token = strtok(NULL, ";");
        int file_count = atoi(token);

        main_t *m_new = malloc(sizeof(main_t));
        strcpy(m_new->word, word);
        m_new->file_count = file_count;
        m_new->m_link = NULL;
        m_new->S_link = NULL;

        if (hash[index].link == NULL)
            hash[index].link = m_new;
        else
        {
            main_t *temp = hash[index].link;
            while (temp->m_link)
                temp = temp->m_link;
            temp->m_link = m_new;
        }

                while ((token = strtok(NULL, ";")) != NULL && token[0] != '#')
        {
            char file_name[100];
            strcpy(file_name, token);
            if (remove_if_present(head, file_name) == SUCCESS)
            {
                token = strtok(NULL, ";"); // skip word count
                continue; // ✅ skip this file since already present
            }

            sub_t *s_new = malloc(sizeof(sub_t));
            strcpy(s_new->file_name, file_name);

            token = strtok(NULL, ";");
            s_new->word_count = atoi(token);
            s_new->sub_link = NULL;

            if (m_new->S_link == NULL)
                m_new->S_link = s_new;
            else
            {
                sub_t *temp2 = m_new->S_link;
                while (temp2->sub_link)
                    temp2 = temp2->sub_link;
                temp2->sub_link = s_new;
            }
        }
    }

    fclose(fptr);
    printf("Database Loaded Successfully!\n");
    db_status = 1;
    return SUCCESS;
}
status remove_if_present(S_list **head, const char *name)
{
    S_list *temp = *head;
    S_list *prev = NULL;

    while (temp)
    {
        if (strcmp(temp->name, name) == 0)
        {
                if (prev == NULL)
                    *head = temp->next;
                else
                    prev->next = temp->next;

                free(temp);  // ✅ Delete node
                return SUCCESS;
        }
        prev = temp;
        temp = temp->next;
    }

    return FAILURE; // Node present but not updated
}
