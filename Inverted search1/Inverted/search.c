#include"main.h"
status search_word(hash_t*hash,char*search)
{
     int index;
        index=tolower(search[0])-'a';
        if(index>25 || index<0)
        {
            if(isdigit(search[0]))
                index=26;
            else 
                index=27;
        }
    if(hash[index].link==NULL)
        return FAILURE;
    else
    {
        main_t*temp=hash[index].link;
        while(temp!=NULL)
        {
            if(strcmp(search,temp->word)==0)
                {
                    printf("%s present in %d file(s)\n",search,temp->file_count);
                    sub_t*temps=temp->S_link;
                    while(temps!=NULL)
                    {
                        printf("In file : %s  %dtime(s)\n",temps->file_name,temps->word_count);
                        temps=temps->sub_link;
                    }
                    return SUCCESS;
                }
            else
            {
                temp=temp->m_link;
            }
        }
        return FAILURE;
    }

}