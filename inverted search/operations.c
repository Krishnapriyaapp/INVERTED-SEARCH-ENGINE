#include "invert.h"

/*--------------------------------------------------------------------
 * Function : check_txt_ext
 * Description : Checks whether given file has .txt extension.
 *
 * Parameters :
 *      fname -> File name
 *
 * Return :
 *      SUCCESS -> Valid .txt file
 *      FAILURE -> Invalid extension
 *------------------------------------------------------------------*/
int check_txt_ext(char *fname)
{
    /* Find last occurrence of '.' */
    char *ext = strrchr(fname, '.');

    /* No extension found */
    if (ext == NULL)
        return FAILURE;

    /* Compare extension with ".txt" */
    if (strcmp(ext, ".txt") == 0)
        return SUCCESS;

    return FAILURE;
}

/*--------------------------------------------------------------------
 * Function : check_duplicate
 * Description : Checks whether file already exists in file list.
 *
 * Parameters :
 *      head  -> File linked list head
 *      fname -> File name to check
 *
 * Return :
 *      SUCCESS -> File not duplicate
 *      FAILURE -> Duplicate file
 *------------------------------------------------------------------*/
int check_duplicate(filename_t *head, char *fname)
{
    while (head != NULL)
    {
        if (strcmp(head->filename, fname) == 0)
            return FAILURE;

        head = head->link;
    }

    return SUCCESS;
}

/*--------------------------------------------------------------------
 * Function : check_file
 * Description : Checks file existence and whether file is empty.
 *
 * Parameters :
 *      fname -> File name
 *
 * Return :
 *      SUCCESS -> Valid file
 *      FAILURE -> File absent or empty
 *------------------------------------------------------------------*/
int check_file(char *fname)
{
    /* Open file in read mode */
    FILE *fp = fopen(fname, "r");

    /* File not present */
    if (fp == NULL)
        return FAILURE;

    /* Move to end of file */
    fseek(fp, 0, SEEK_END);

    /* Empty file check */
    if (ftell(fp) == 0)
    {
        fclose(fp);
        return FAILURE;
    }

    fclose(fp);

    return SUCCESS;
}

/*--------------------------------------------------------------------
 * Function : insert_file
 * Description : Inserts valid file into file linked list.
 *
 * Parameters :
 *      head  -> Head pointer of file list
 *      fname -> File name
 *
 * Return :
 *      SUCCESS / FAILURE
 *------------------------------------------------------------------*/
int insert_file(filename_t **head, char *fname)
{
    /* Create new node */
    filename_t *new = malloc(sizeof(filename_t));

    if (new == NULL)
        return FAILURE;

    /* Store file name */
    strcpy(new->filename, fname);

    new->link = NULL;

    /* First node insertion */
    if (*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    /* Traverse till last node */
    filename_t *temp = *head;

    while (temp->link)
        temp = temp->link;

    /* Link new node */
    temp->link = new;

    return SUCCESS;
}

/*--------------------------------------------------------------------
 * Function : file_validation
 * Description : Validates input file before inserting into file list.
 *
 * Validation :
 *      - .txt extension
 *      - Duplicate file
 *      - File existence
 *      - Empty file
 *
 * Parameters :
 *      head  -> File list head
 *      fname -> File name
 *
 * Return :
 *      SUCCESS / FAILURE
 *------------------------------------------------------------------*/
int file_validation(filename_t **head, char *fname)
{
    /* Check .txt extension */
    if (check_txt_ext(fname) == FAILURE)
    {
        printf("INFO: %s is not a .txt file\n", fname);

        return FAILURE;
    }

    /* Duplicate file check */
    if (check_duplicate(*head, fname) == FAILURE)
    {
        printf("INFO: Duplicate file %s\n", fname);

        return FAILURE;
    }

    /* File existence & empty check */
    if (check_file(fname) == FAILURE)
    {
        printf("INFO: %s does not exist or is empty\n",
               fname);

        return FAILURE;
    }

    /* Insert file into list */
    if (insert_file(head, fname) == FAILURE)
    {
        printf("ERROR: Unable to insert %s\n", fname);

        return FAILURE;
    }

    printf("%s inserted successfully.\n", fname);

    return SUCCESS;
}

/*--------------------------------------------------------------------
 * Function : create_main_node
 * Description : Creates main node for a new word.
 *
 * Parameters :
 *      word     -> Word to store
 *      filename -> File name
 *
 * Return :
 *      Pointer to created main node
 *------------------------------------------------------------------*/
main_node_t *create_main_node(char *word, char *filename)
{
    /* Allocate memory for main node */
    main_node_t *new = malloc(sizeof(main_node_t));

    if (!new)
        return NULL;

    /* Store word */
    strcpy(new->word, word);

    /* First file count */
    new->file_count = 1;

    new->link = NULL;

    /*--------------------------------------------------------------
     * Create first sub node
     *-------------------------------------------------------------*/
    new->sub_link = create_sub_node(filename);

    if (new->sub_link == NULL)
    {
        free(new);
        return NULL;
    }

    return new;
}

/*--------------------------------------------------------------------
 * Function : create_sub_node
 * Description : Creates sub node for file information.
 *
 * Parameters :
 *      filename -> File name
 *
 * Return :
 *      Pointer to created sub node
 *------------------------------------------------------------------*/
sub_node_t *create_sub_node(char *filename)
{
    /* Allocate memory */
    sub_node_t *new = malloc(sizeof(sub_node_t));

    if (new == NULL)
        return NULL;

    /* Store file name */
    strcpy(new->filename, filename);

    /* Initial word count */
    new->word_count = 1;

    new->link = NULL;

    return new;
}

/*--------------------------------------------------------------------
 * Function : hash_function
 * Description : Generates hash index for a word.
 *
 * Logic :
 *      a-z -> 0 to 25
 *      others -> 26
 *
 * Parameters :
 *      word -> Input word
 *
 * Return :
 *      Hash index
 *------------------------------------------------------------------*/
int hash_function(char *word)
{
    /* Lowercase letters */
    if (word[0] >= 'a' && word[0] <= 'z')
        return word[0] - 'a';

    /* Uppercase letters */
    else if (word[0] >= 'A' && word[0] <= 'Z')
        return word[0] - 'A';

    /* Special characters / numbers */
    else
        return 26;
}

/*--------------------------------------------------------------------
 * Function : display_file_list
 * Description : Displays validated file linked list.
 *
 * Parameters :
 *      head -> File linked list head
 *------------------------------------------------------------------*/
void display_file_list(filename_t *head)
{
    /* Empty list */
    if (head == NULL)
    {
        printf("No valid files found.\n");
    }

    printf("head->");

    while (head)
    {
        printf("%s", head->filename);

        if (head->link)
            printf(" -> ");

        head = head->link;
    }

    printf(" ->NULL\n");
}

/*--------------------------------------------------------------------
 * Function : validate_dbase_file
 * Description : Validates saved database file format.
 *
 * Parameters :
 *      fname -> Database file name
 *
 * Return :
 *      SUCCESS / FAILURE
 *------------------------------------------------------------------*/
int validate_dbase_file(char *fname)
{
    /* Validate extension */
    if (check_txt_ext(fname) == FAILURE)
    {
        printf("Error: database file must be .txt\n");

        return FAILURE;
    }

    /* Open database file */
    FILE *fp = fopen(fname, "r");

    if (!fp)
    {
        perror("ERROR");

        return FAILURE;
    }

    char line[512];

    int valid = 1;

    /*--------------------------------------------------------------
     * Validate each line format
     *-------------------------------------------------------------*/
    while (fgets(line, sizeof(line), fp))
    {
        int len = strlen(line);

        /* Minimal valid format check */
        if (len < 3)
        {
            valid = 0;
            break;
        }

        /* Line should start and end with # */
        if (line[0] != '#' ||
            line[len - 2] != '#')
        {
            valid = 0;
            break;
        }
    }

    fclose(fp);

    if (!valid)
    {
        printf("ERROR: Invalid database file format\n");

        return FAILURE;
    }

    return SUCCESS;
}

/*--------------------------------------------------------------------
 * Function : is_file_in_db
 * Description : Checks whether given file already exists
 *               in saved database.
 *
 * Parameters :
 *      dbfile -> Database file
 *      fname  -> File name to search
 *
 * Return :
 *      SUCCESS -> File exists
 *      FAILURE -> File not found
 *------------------------------------------------------------------*/
int is_file_in_db(char *dbfile, char *fname)
{
    FILE *fp = fopen(dbfile, "r");

    if (!fp)
        return FAILURE;

    int index, file_count, wc;

    char word[WORD_SIZE];
    char db_fname[FILE_SIZE];

    /* Traverse database file */
    while (fscanf(fp,
                  "#%d;%[^;];%d;",
                  &index,
                  word,
                  &file_count) == 3)
    {
        for (int i = 0; i < file_count; i++)
        {
            fscanf(fp,
                   "%[^;];%d;",
                   db_fname,
                   &wc);

            /* File found */
            if (strcmp(db_fname, fname) == 0)
            {
                fclose(fp);

                return SUCCESS;
            }
        }

        /* Consume ending '#' */
        fscanf(fp, "#\n");
    }

    fclose(fp);

    return FAILURE;
}

/*--------------------------------------------------------------------
 * Function : remove_duplicate_files
 * Description : Removes files already present in database
 *               from file linked list.
 *
 * Parameters :
 *      head   -> File linked list head
 *      dbfile -> Saved database file
 *------------------------------------------------------------------*/
void remove_duplicate_files(filename_t **head,
                            char *dbfile)
{
    filename_t *curr = *head;
    filename_t *prev = NULL;

    while (curr)
    {
        /*----------------------------------------------------------
         * File already exists in database
         *---------------------------------------------------------*/
        if (is_file_in_db(dbfile,
                          curr->filename) == SUCCESS)
        {
            printf("INFO: %s already exists in database. "
                   "Removing from list.\n",
                   curr->filename);

            /* Remove first node */
            if (prev == NULL)
            {
                *head = curr->link;

                free(curr);

                curr = *head;
            }

            /* Remove middle/last node */
            else
            {
                prev->link = curr->link;

                free(curr);

                curr = prev->link;
            }
        }

        /* Move to next node */
        else
        {
            prev = curr;
            curr = curr->link;
        }
    }
}

