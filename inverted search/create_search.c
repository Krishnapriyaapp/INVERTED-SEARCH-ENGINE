#include "invert.h"

int create_database(filename_t *fhead, hash_t *arr)
{
    /* Buffer to store word read from file */
    char word[WORD_SIZE];

    /* Traverse file linked list */
    filename_t *temp = fhead;

    while (temp)
    {
        /* Open file in read mode */
        FILE *fp = fopen(temp->filename, "r");

        /* If file opening fails */
        if (!fp)
        {
            temp = temp->link;
            continue;
        }
        while (fscanf(fp, "%s", word) != EOF)
        {
            /* Generate hash index */
            int index = hash_function(word);

            /* Traverse main node list */
            main_node_t *mtemp = arr[index].link;
            main_node_t *mprev = NULL;

            while (mtemp)
            {
                /* Word already exists */
                if (strcmp(mtemp->word, word) == 0)
                    break;

                mprev = mtemp;
                mtemp = mtemp->link;
            }

            if (mtemp)
            {
                /* Traverse sub node list */
                sub_node_t *stemp = mtemp->sub_link;
                sub_node_t *sprev = NULL;

                while (stemp)
                {
                    /* File already exists */
                    if (strcmp(stemp->filename,
                               temp->filename) == 0)
                    {
                        break;
                    }

                    sprev = stemp;
                    stemp = stemp->link;
                }

               
                if (stemp)
                {
                    stemp->word_count++;
                }
                else
                {
                    /* Create new sub node */
                    sub_node_t *new_sub =
                        create_sub_node(temp->filename);

                    /* Insert sub node */
                    if (sprev == NULL)
                        mtemp->sub_link = new_sub;
                    else
                        sprev->link = new_sub;

                    /* Increment file count */
                    mtemp->file_count++;
                }
            }

            else
            {
                /* Create main node */
                main_node_t *new_main =
                    create_main_node(word,
                                     temp->filename);

                /* Insert main node */
                if (mprev == NULL)
                    arr[index].link = new_main;
                else
                    mprev->link = new_main;
            }
        }

        /* Close file */
        fclose(fp);

        /* Move to next file */
        temp = temp->link;
    }

    return SUCCESS;
}

/*--------------------------------------------------------------------
 * Function : search_word
 * Description : Searches given word in database and displays
 *               file details with occurrence count.
 *
 * Parameters :
 *      arr  -> Hash table array
 *      word -> Word to be searched
 *
 * Return :
 *      SUCCESS -> Word found
 *      FAILURE -> Word not found
 *------------------------------------------------------------------*/
int search_word(hash_t *arr, char *word)
{
    /* Generate hash index */
    int index = hash_function(word);

    /*--------------------------------------------------------------
     * Check whether hash index is empty
     *-------------------------------------------------------------*/
    if (arr[index].link == NULL)
    {
        printf("Word \"%s\" not found in database.\n",
               word);

        return FAILURE;
    }

    /* Traverse main node list */
    main_node_t *mtemp = arr[index].link;

    while (mtemp)
    {
        /*----------------------------------------------------------
         * Word found
         *---------------------------------------------------------*/
        if (strcmp(mtemp->word, word) == 0)
        {
            printf("Word \"%s\" is present in %d files.\n",
                   mtemp->word,
                   mtemp->file_count);

            /* Traverse sub node list */
            sub_node_t *stemp = mtemp->sub_link;

            while (stemp)
            {
                printf("In %s : %d time(s)\n",
                       stemp->filename,
                       stemp->word_count);

                stemp = stemp->link;
            }

            return SUCCESS;
        }

        /* Move to next main node */
        mtemp = mtemp->link;
    }

    /*--------------------------------------------------------------
     * Word not found
     *-------------------------------------------------------------*/
    printf("Word \"%s\" not found in database.\n",
           word);

    return FAILURE;
}
