#include <stdio.h>
#include "main.h"

int db_status = 0, db_saved = 0; // Status flags for database and save operations

int main(int argc, char* argv[])
{
    hash_t hash_table[28]; // Hash table with 28 indexes
    int choice;

    // Initialize hash table
    for (int i = 0; i < 28; i++)
    {
        hash_table[i].index = i;
        hash_table[i].link = NULL;
    }

    S_list *head = NULL; // File list head pointer

    // Validate given input files
    if (read_validate(argc, argv, &head) != SUCCESS)
    {
        printf("Validation Failed\n");
        return FAILURE;
    }

    printf("Validation Success\n");

    // Menu loop
    do
    {
        // Display menu
        printf("\n┌──────────────────────────────────────────┐\n");
        printf("│          📚 INVERTED INDEX MENU 📚       │\n");
        printf("├──────────────────────────────────────────┤\n");
        printf("│ 1️⃣  Create Database                       │\n");
        printf("│ 2️⃣  Display Database                      │\n");
        printf("│ 3️⃣  Search a Word                         │\n");
        printf("│ 4️⃣  Save Database to File                 │\n");
        printf("│ 5️⃣  Update Database from Saved File       │\n");
        printf("│ 6️⃣  Exit Program                          │\n");
        printf("└──────────────────────────────────────────┘\n");
        printf("👉 Enter your choice: ");

        scanf("%d", &choice); // Read user menu option

        switch (choice)
        {
            case 1: // Create database
                if (create_database(hash_table, head) != SUCCESS)
                {
                    printf("All files are already updated! No new files to add ❌\n");
                }
                else 
                {
                    printf("Create database Successfully done.......\n");
                    db_status = 1; // Database is now ready
                }
                break;

            case 2: // Display database
                display_database(hash_table);
                break;

            case 3: // Search a word
            {
                char search[30];
                printf("Enter the word to search : \n");
                scanf("%s", search);

                if (db_status == 0)
                {
                    printf("\nDatabase is Empty! Create or Update first.\n");
                }
                else if (search_word(hash_table, search) != SUCCESS)
                {
                    printf("%s not present in the database\n", search);
                }
                break;
            }

            case 4: // Save database
            {
                char getfile[30];
                printf("Enter the file name : ");
                scanf("%s", getfile);

                if (db_status == 0)
                {
                    printf("\nDatabase is Empty! Create or Update first.\n");
                }
                else if (db_saved == 1)
                {
                    printf("Database is already saved\n");
                }
                else if (save_database(hash_table, getfile) == SUCCESS)
                {
                    printf("Save database Successfully done....\n");
                    db_saved = 1; // Mark saved
                }
                else
                {
                    printf("Save database Failed!\n");
                }
                break;
            }

            case 5: // Update database from saved file
            {
                char filename[30];
                printf("Enter the filename to update from : ");
                scanf("%s", filename);

                char *ext = strrchr(filename, '.'); // Extension check

                if (!ext || strcmp(ext, ".txt") != 0)
                {
                    printf("Error: Invalid file extension for %s. Expected .txt \n", filename);
                    break;
                }

                if (db_status == 1)
                {
                    printf("Database is already Updated.\n");
                    break;
                }

                if (update_database(hash_table, filename, &head) == SUCCESS)
                {
                    printf("Update database Successfully done....\n");
                }
                break;
            }

            case 6: // Exit program
                printf("Exiting............\n");
                return SUCCESS;

            default:
                printf("Invalid choice! Please select a valid option.\n");
                break;
        }

    } while (choice != 6);

    return SUCCESS;
}
