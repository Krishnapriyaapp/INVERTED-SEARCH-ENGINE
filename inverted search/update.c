#include "invert.h"

/*--------------------------------------------------------------------
 * Function : update_database
 * Description : Updates hash table database from saved database file.
 *
 * Parameters :
 *      arr    -> Hash table array
 *      dbfile -> Saved database file
 *
 * Return :
 *      SUCCESS / FAILURE
 *
 * Logic :
 *      - Read database file record by record
 *      - Create:
 *          -> Main nodes
 *          -> Sub nodes
 *      - Insert them into hash table
 *------------------------------------------------------------------*/
int update_database(hash_t *arr, char *dbfile)
{
    /* Open database file in read mode */
    FILE *fp = fopen(dbfile, "r");

    if (fp == NULL)
    {
        perror("fopen");

        return FAILURE;
    }

    char ch;

    /*--------------------------------------------------------------
     * Read database file till EOF
     *-------------------------------------------------------------*/
    while ((ch = fgetc(fp)) != EOF)
    {
        /*----------------------------------------------------------
         * Each valid record should start with '#'
         *---------------------------------------------------------*/
        if (ch != '#')
            continue;

        int index;
        int file_count;

        char word[WORD_SIZE];

        /*----------------------------------------------------------
         * Read:
         *      index ; word ; file_count
         *---------------------------------------------------------*/
        if (fscanf(fp,
                   "%d;%[^;];%d;",
                   &index,
                   word,
                   &file_count) != 3)
        {
            break;
        }

        /*----------------------------------------------------------
         * Create main node
         *---------------------------------------------------------*/
        main_node_t *mnew =
            malloc(sizeof(main_node_t));

        if (!mnew)
            return FAILURE;

        /* Store word */
        strcpy(mnew->word, word);

        /* Reset file count */
        mnew->file_count = 0;

        mnew->sub_link = NULL;
        mnew->link = NULL;

        /*----------------------------------------------------------
         * Sub node list pointers
         *---------------------------------------------------------*/
        sub_node_t *shead = NULL;
        sub_node_t *stail = NULL;

        /*----------------------------------------------------------
         * Create sub nodes based on file_count
         *---------------------------------------------------------*/
        for (int i = 0; i < file_count; i++)
        {
            char fname[FILE_SIZE];

            int wcount;

            /* Read filename and word count */
            fscanf(fp,
                   "%[^;];%d;",
                   fname,
                   &wcount);

            /* Create sub node */
            sub_node_t *snew =
                malloc(sizeof(sub_node_t));

            if (!snew)
                return FAILURE;

            /* Store data */
            strcpy(snew->filename, fname);

            snew->word_count = wcount;

            snew->link = NULL;

            /*------------------------------------------------------
             * Insert sub node
             *-----------------------------------------------------*/
            if (shead == NULL)
            {
                shead = stail = snew;
            }
            else
            {
                stail->link = snew;
                stail = snew;
            }

            /* Increment file count */
            mnew->file_count++;
        }

        /* Link sub node list to main node */
        mnew->sub_link = shead;

        /*----------------------------------------------------------
         * Insert main node into hash table
         *---------------------------------------------------------*/
        if (arr[index].link == NULL)
        {
            arr[index].link = mnew;
        }
        else
        {
            main_node_t *temp = arr[index].link;

            while (temp->link)
                temp = temp->link;

            temp->link = mnew;
        }

        /*----------------------------------------------------------
         * Consume remaining characters till end of line
         * Skip trailing '#'
         *---------------------------------------------------------*/
        while ((ch = fgetc(fp)) != '\n' &&
                ch != EOF);
    }

    fclose(fp);

    return SUCCESS;
}
