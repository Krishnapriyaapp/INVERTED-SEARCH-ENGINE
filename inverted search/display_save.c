#include "invert.h"

/*--------------------------------------------------------------------
 * Function : display_database
 * Description : Displays complete inverted search database.
 *
 * Parameters :
 *      arr -> Hash table array
 *
 * Return :
 *      SUCCESS
 *
 * Logic :
 *      - Traverse each index of hash table
 *      - Display:
 *          -> Word
 *          -> Number of files
 *          -> File names
 *          -> Word occurrence count
 *------------------------------------------------------------------*/
int display_database(hash_t *arr)
{
    /* Display table heading */
    printf("\n------------------ DATABASE ------------------\n");

    printf("%-10s | %-20s | %-10s | %-20s | %-10s\n",
           "HashIdx",
           "Word",
           "FileCount",
           "FileName",
           "WordCount");

    printf("-------------------------------------------------------------------------------\n");

    /*--------------------------------------------------------------
     * Traverse entire hash table
     *-------------------------------------------------------------*/
    for (int i = 0; i < HASH_SIZE; i++)
    {
        /* Point to main node list */
        main_node_t *mtemp = arr[i].link;

        /* Traverse main nodes */
        while (mtemp)
        {
            /*------------------------------------------------------
             * Print first sub node along with main node details
             *-----------------------------------------------------*/
            printf("%-10d | %-20s | %-10d | %-20s | %-10d\n",
                   i,
                   mtemp->word,
                   mtemp->file_count,
                   mtemp->sub_link->filename,
                   mtemp->sub_link->word_count);

            /*------------------------------------------------------
             * Traverse remaining sub nodes
             *-----------------------------------------------------*/
            sub_node_t *stemp = mtemp->sub_link->link;

            while (stemp)
            {
                printf("%-10s | %-20s | %-10s | %-20s | %-10d\n",
                       "",
                       "",
                       "",
                       stemp->filename,
                       stemp->word_count);

                stemp = stemp->link;
            }

            /* Move to next main node */
            mtemp = mtemp->link;
        }
    }

    printf("-------------------------------------------------------------------------------\n");

    return SUCCESS;
}

/*--------------------------------------------------------------------
 * Function : save_database
 * Description : Saves inverted search database into text file.
 *
 * Parameters :
 *      arr -> Hash table array
 *
 * Return :
 *      SUCCESS / FAILURE
 *
 * File Format :
 *      #index;word;filecount;filename;wordcount;#
 *------------------------------------------------------------------*/
int save_database(hash_t *arr)
{
    char fname[FILE_SIZE];

    /*--------------------------------------------------------------
     * Get output file name from user
     *-------------------------------------------------------------*/
    printf("Enter file name to save database(.txt): ");

    scanf("%s", fname);

    /*--------------------------------------------------------------
     * Validate .txt extension
     *-------------------------------------------------------------*/
    if (check_txt_ext(fname) == FAILURE)
    {
        printf("Error: File must be a .txt file\n");

        return FAILURE;
    }

    /* Open file in write mode */
    FILE *fp = fopen(fname, "w");

    /* File opening failure */
    if (fp == NULL)
    {
        perror("fopen");
        return FAILURE;
    }

    /*--------------------------------------------------------------
     * Traverse entire hash table
     *-------------------------------------------------------------*/
    for (int i = 0; i < HASH_SIZE; i++)
    {
        main_node_t *mtemp = arr[i].link;

        /* Traverse main node list */
        while (mtemp)
        {
            /*------------------------------------------------------
             * Write main node details
             *-----------------------------------------------------*/
            fprintf(fp,
                    "#%d;%s;%d;",
                    i,
                    mtemp->word,
                    mtemp->file_count);

            /*------------------------------------------------------
             * Traverse sub node list
             *-----------------------------------------------------*/
            sub_node_t *stemp = mtemp->sub_link;

            while (stemp)
            {
                fprintf(fp,
                        "%s;%d;",
                        stemp->filename,
                        stemp->word_count);

                stemp = stemp->link;
            }

            /* End of one database entry */
            fprintf(fp, "#\n");

            /* Move to next main node */
            mtemp = mtemp->link;
        }
    }

    /* Close file */
    fclose(fp);

    return SUCCESS;
}