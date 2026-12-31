#include "invert.h"

/*--------------------------------------------------------------------
 * Function : main
 * Description : Driver function for Inverted Search Project.
 *
 * Features :
 *      1. Create Database
 *      2. Display Database
 *      3. Search Word
 *      4. Update Database
 *      5. Save Database
 *
 * Input :
 *      Command line arguments containing file names
 *
 * Example :
 *      ./a.out file1.txt file2.txt
 *------------------------------------------------------------------*/
int main(int argc, char *argv[])
{
    /*--------------------------------------------------------------
     * Check command line arguments
     *-------------------------------------------------------------*/
    if (argc < 2)
    {
        printf("Usage: ./a.out <file1.txt> <file2.txt> ...\n");

        return FAILURE;
    }

    /*--------------------------------------------------------------
     * File Validation
     * Create linked list of valid files
     *-------------------------------------------------------------*/
    filename_t *fhead = NULL;

    for (int i = 1; i < argc; i++)
    {
        file_validation(&fhead, argv[i]);
    }

    /* Display validated files */
    display_file_list(fhead);

    /*--------------------------------------------------------------
     * Hash Table Initialization
     *-------------------------------------------------------------*/
    hash_t arr[HASH_SIZE];

    for (int i = 0; i < HASH_SIZE; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }

    /*--------------------------------------------------------------
     * Flags
     *-------------------------------------------------------------*/

    /* Database created in memory */
    int db_created = 0;

    /* Database updated from saved file */
    int db_updated = 0;

    int choice;

    /* Buffer for search word */
    char word[WORD_SIZE];

    /*--------------------------------------------------------------
     * Menu Driven Program
     *-------------------------------------------------------------*/
    do
    {
        printf("\n--------- INVERTED SEARCH MENU ---------\n");

        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Update Database\n");
        printf("5. Save Database\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");

        scanf("%d", &choice);

        switch (choice)
        {

            /*======================================================
             * CREATE DATABASE
             *=====================================================*/
            case 1:

                /* No files available */
                if (fhead == NULL)
                {
                    printf("No new files to process. "
                           "Create not allowed.\n");

                    break;
                }

                /* Prevent duplicate creation */
                if (db_created && !db_updated)
                {
                    printf("Database has already been created. "
                           "Create not allowed.\n");

                    break;
                }

                /* Create database */
                if (create_database(fhead, arr) == SUCCESS)
                {
                    printf("%s\n",
                           db_updated ?
                           "Database updated with new files successfully."
                           :
                           "Database created successfully.");

                    db_created = 1;

                    /* All files processed */
                    fhead = NULL;
                }
                else
                {
                    printf("Failed to process files.\n");
                }

                break;

            /*======================================================
             * DISPLAY DATABASE
             *=====================================================*/
            case 2:

                /* Database not available */
                if (!db_created && !db_updated)
                {
                    printf("Database not created yet! "
                           "Please create or update first.\n");

                    break;
                }

                /* Display database */
                display_database(arr);

                break;

            /*======================================================
             * SEARCH WORD
             *=====================================================*/
            case 3:

                /* Database not available */
                if (!db_created && !db_updated)
                {
                    printf("Database not created yet! "
                           "Cannot search.\n");

                    break;
                }

                /* Get search word */
                printf("Enter word to search: ");

                scanf("%s", word);

                /* Search word */
                search_word(arr, word);

                break;

            /*======================================================
             * UPDATE DATABASE
             *=====================================================*/
            case 4:
            {
                /* Prevent multiple updates */
                if (db_updated)
                {
                    printf("Database already updated. "
                           "Update not allowed again.\n");

                    break;
                }

                char dbfile[FILE_SIZE];

                /* Get database file name */
                printf("Enter database file name: ");

                scanf("%s", dbfile);

                /* Validate database file */
                if (validate_dbase_file(dbfile) == FAILURE)
                    break;

                /* Update database */
                if (update_database(arr, dbfile) == FAILURE)
                {
                    printf("Failed to update database.\n");

                    break;
                }

                printf("Database updated successfully.\n");

                db_updated = 1;

                /*--------------------------------------------------
                 * Remove duplicate files from file list
                 *-------------------------------------------------*/
                remove_duplicate_files(&fhead, dbfile);

                /* Display remaining files */
                if (fhead != NULL)
                {
                    printf("Remaining files after update: ");

                    filename_t *temp = fhead;

                    while (temp)
                    {
                        printf("%s", temp->filename);

                        if (temp->link)
                            printf(", ");

                        temp = temp->link;
                    }

                    printf("\n");
                }
                else
                {
                    printf("No new files remaining after update.\n");
                }

                break;
            }

            /*======================================================
             * SAVE DATABASE
             *=====================================================*/
            case 5:

                /* Database not available */
                if (!db_created && !db_updated)
                {
                    printf("Database not created yet. "
                           "Cannot save.\n");

                    break;
                }

                /* Save database */
                if (save_database(arr) == SUCCESS)
                {
                    printf("Database saved successfully.\n");
                }
                else
                {
                    printf("Failed to save database.\n");
                }

                break;

            /*======================================================
             * EXIT
             *=====================================================*/
            case 6:

                printf("Exiting program.\n");

                break;

            /*======================================================
             * INVALID CHOICE
             *=====================================================*/
            default:

                printf("Invalid choice! "
                       "Please enter 1-6.\n");
        }

    } while (choice != 6);

    return SUCCESS;
}