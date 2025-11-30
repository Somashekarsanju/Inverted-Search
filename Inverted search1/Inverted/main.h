#ifndef MAIN_H
#define MAIN_H
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include <ctype.h>
typedef enum
{
 SUCCESS,
 FAILURE
}status;
typedef struct subnode
{
    char file_name[100];
    int word_count;
    struct subnode *sub_link;
}sub_t;
typedef struct main_node
{
    char word[100];
    struct main_node *m_link;
    int file_count;
    sub_t *S_link;
}main_t;
typedef struct hashtable
{
    int index;
    main_t*link;
}hash_t;


typedef struct list
{
    char name[100];
    int updated;
    struct list*next;
}S_list;
extern int db_status,db_saved;
status read_validate(int argc,char*argv[],S_list**head);
status insert_first(S_list **head, char *name);
status create_database(hash_t *hash,S_list *head);
void display_database(hash_t *hash);
status search_word(hash_t*hash,char*search);
status save_database(hash_t*hash,char*getfile);
status remove_if_present(S_list **head, const char *name);
status update_database(hash_t*hash,const char*file, S_list**head);
#endif
