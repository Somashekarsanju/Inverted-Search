#include "main.h"
status save_database(hash_t*hash,char*getfile)
{
      char *ext = strrchr(getfile, '.');
    if (!ext || strcmp(ext, ".txt") != 0)
    {
        printf("Error: Invalid file extension for %s. Expected .txt \n", getfile);
        return FAILURE;
    }
       FILE*fptr=fopen(getfile,"w");
            if(fptr==NULL)
            {
                printf("File is not present in that name\n");
                return FAILURE;
            }
        for (int i = 0; i < 28; i++)
    {
        main_t *temp = hash[i].link;
        if (temp == NULL)
            continue;

        while (temp != NULL)
        {
            fprintf(fptr, "#%d;%s;%d;", i, temp->word, temp->file_count);

            sub_t *sub = temp->S_link;
            while (sub != NULL)
            {
                fprintf(fptr, "%s;%d;", sub->file_name, sub->word_count);
                sub = sub->sub_link;
            }

            fprintf(fptr, "#\n"); 
            temp = temp->m_link;
        }
    }

    fclose(fptr);
    printf("Database successfully saved to file: %s\n", getfile);
    db_saved=1;
    return SUCCESS;
}