#ifndef INVERT_H
#define INVERT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FAILURE -1

/* Operation success */
#define SUCCESS 0

/* Maximum word size */
#define WORD_SIZE 25

/* Maximum file name size */
#define FILE_SIZE 50

/* Total hash table size */
#define HASH_SIZE 27

typedef struct file
{
    /* Stores file name */
    char filename[FILE_SIZE];

    /* Pointer to next file node */
    struct file *link;

} filename_t;

typedef struct sub_node
{
    /* File name where word exists */
    char filename[FILE_SIZE];

    /* Number of times word repeated in file */
    int word_count;

    /* Pointer to next sub node */
    struct sub_node *link;

} sub_node_t;

typedef struct main_node
{
    /* Word stored in database */
    char word[WORD_SIZE];

    /* Number of files containing the word */
    int file_count;

    /* Pointer to sub node list */
    sub_node_t *sub_link;

    /* Pointer to next main node */
    struct main_node *link;

} main_node_t;
typedef struct hash
{
    /* Hash index */
    int index;

    /* Pointer to main node list */
    main_node_t *link;

} hash_t;

int file_validation(filename_t **head, char *fname);

/*--------------------------------------------------------------------
 * Function : create_main_node
 * Description : Creates main node for new word.
 *------------------------------------------------------------------*/
main_node_t *create_main_node(char *word, char *filename);

/*--------------------------------------------------------------------
 * Function : create_sub_node
 * Description : Creates sub node for file details.
 *------------------------------------------------------------------*/
sub_node_t *create_sub_node(char *filename);

/*--------------------------------------------------------------------
 * Function : hash_function
 * Description : Generates hash index for word.
 *------------------------------------------------------------------*/
int hash_function(char *word);

/*--------------------------------------------------------------------
 * Function : check_txt_ext
 * Description : Checks whether file has .txt extension.
 *------------------------------------------------------------------*/
int check_txt_ext(char *fname);

/*--------------------------------------------------------------------
 * Function : display_file_list
 * Description : Displays all files in file linked list.
 *------------------------------------------------------------------*/
void display_file_list(filename_t *head);

/*--------------------------------------------------------------------
 * Function : validate_dbase_file
 * Description : Validates saved database file.
 *------------------------------------------------------------------*/
int validate_dbase_file(char *fname);

/*--------------------------------------------------------------------
 * Function : remove_duplicate_files
 * Description : Removes duplicate files from file linked list.
 *------------------------------------------------------------------*/
void remove_duplicate_files(filename_t **head,
                            char *dbfile);

/*====================================================================
 * Main Function Prototypes
 *===================================================================*/

/*--------------------------------------------------------------------
 * Function : create_database
 * Description : Creates inverted search database.
 *------------------------------------------------------------------*/
int create_database(filename_t *fhead,
                    hash_t *arr);

/*--------------------------------------------------------------------
 * Function : display_database
 * Description : Displays complete database.
 *------------------------------------------------------------------*/
int display_database(hash_t *arr);

/*--------------------------------------------------------------------
 * Function : search_word
 * Description : Searches word in database.
 *------------------------------------------------------------------*/
int search_word(hash_t *arr,
                char *word);

/*--------------------------------------------------------------------
 * Function : save_database
 * Description : Saves database into text file.
 *------------------------------------------------------------------*/
int save_database(hash_t *arr);

/*--------------------------------------------------------------------
 * Function : update_database
 * Description : Updates database from saved file.
 *------------------------------------------------------------------*/
int update_database(hash_t *arr,
                    char *db_file);

#endif