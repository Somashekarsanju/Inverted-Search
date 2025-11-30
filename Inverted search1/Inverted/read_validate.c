#include "main.h"

/*  Validate input files + insert into linked list */
status read_validate(int argc, char *argv[], S_list **head)
{
    if (argc < 2)  // No files provided
    {
        printf("⚠️  Please provide input text files as arguments.\n");
        return FAILURE;
    }

    for (int i = 1; i < argc; i++)
    {
        /*  Validate .txt extension */
        char *ext = strrchr(argv[i], '.');
        if (!ext || strcmp(ext, ".txt") != 0)
        {
            printf("❌ Invalid file extension: %s (Only .txt allowed)\n", argv[i]);
            continue;
        }

        /*  Check if file exists */
        FILE *fptr = fopen(argv[i], "r");
        if (fptr == NULL)
        {
            printf("❌ File not found: %s\n", argv[i]);
            continue;
        }

        /*  Check if file is empty */
        fseek(fptr, 0, SEEK_END);
        long size = ftell(fptr);
        fclose(fptr);

        if (size == 0)
        {
            printf("⚠️  File is empty: %s (Skipping)\n", argv[i]);
            continue;
        }

        /* ✅ Insert into linked list if not duplicate */
        if (insert_first(head, argv[i]) == FAILURE)
        {
            printf("🔁 Duplicate file ignored: %s\n", argv[i]);
        }
        else
        {
            printf("✅ File accepted: %s\n", argv[i]);
        }
    }

    /*  Ensure at least one valid entry */
    if (*head == NULL)
    {
        printf("❌ No valid files to process.\n");
        return FAILURE;
    }

    printf("\n✅ All valid files are added successfully!\n");
    return SUCCESS;
}

/*  Insert file into S_list */
status insert_first(S_list **head, char *name)
{
    S_list *temp = *head;

    /*  Check duplicate filename in list */
    while (temp != NULL)
    {
        if (strcmp(temp->name, name) == 0)
            return FAILURE;
        temp = temp->next;
    }

    /*  Create new node */
    S_list *new = malloc(sizeof(S_list));
    if (new == NULL)  // Memory check
    {
        printf("❌ Memory allocation failed\n");
        return FAILURE;
    }

    /* Insert at beginning */
    strcpy(new->name, name);
    new->updated = 0;   // Mark as not processed yet
    new->next = *head;
    *head = new;

    return SUCCESS;
}