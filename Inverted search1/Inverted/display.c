#include "main.h"

void display_database(hash_t *hash)
{
    if (db_status == 0)
    {
        printf("\nDatabase is Empty. Create or Update first!\n");
        return;
    }
    printf("\n==================== DATABASE CONTENT ====================\n");

    for (int i = 0; i < 28; i++)
    {
        main_t *temp = hash[i].link;
        if (temp == NULL)
            continue; 

        while (temp != NULL)
        {
            printf("[%d]     [%s]  %d.file(s) : ",i, temp->word, temp->file_count);

            sub_t *sub = temp->S_link;
            while (sub != NULL)
            {
                printf("File : %-10s : %dtime(s) ", sub->file_name, sub->word_count);
                sub = sub->sub_link;
            }

            printf("\n");
            temp = temp->m_link;
        }

        printf("\n");
    }

    printf("===========================================================\n");
}