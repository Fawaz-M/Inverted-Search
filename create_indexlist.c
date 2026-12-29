/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 14:20:10 IST
*File           :create_indexlist
*Title          :To create the index list.
*Description    :Before starting 'search phase', open the Database File and read the word structure and store
		:it in a LinkedList. This helps to avoid the overhead of accessing files from file always will be
		:reduced. So open Database file in read mode, read each word& related files info, and store in a
		:LinkedList node. Read till the file is completely converted to LinkedList. Make sure the sorted
		:order is stil maintained.
****************************************************************************************************************************************************/
#include "inverted_search.h"

/* Helper: inserts a Word node in alphabetical order into a bucket list */
static Word* insert_word_sorted(Word *head, Word *new_node)
{
    if (head == NULL || strcmp(new_node->word, head->word) < 0)
    {
        new_node->link = head;
        return new_node;
    }

    Word *curr = head;
    while (curr->link != NULL && strcmp(curr->link->word, new_node->word) < 0)
    {
        curr = curr->link;
    }

    new_node->link = curr->link;
    curr->link = new_node;
    return head;
}

/* Reconstructs a sorted Word linked list (with SubNodes) from the saved database file */
Word* create_indexlist(FILE *Index_file, Word *Index_List)
{
    if (Index_file == NULL)
    {
        return Index_List;
    }

    char line[LINE_SIZE];

    while (fgets(line, sizeof(line), Index_file) != NULL)
    {
        /* Remove trailing newline or carriage return */
        line[strcspn(line, "\r\n")] = '\0';

        /* Skip empty lines and index header lines like "#7;" or "#:7;" */
        if (line[0] == '\0' || line[0] == '#')
        {
            continue;
        }

        /* Expected record format: word;file_count;file1;count1;file2;count2;# */
        char *word_str = strtok(line, ";");
        char *fcount_str = strtok(NULL, ";");

        if (word_str == NULL || fcount_str == NULL)
        {
            continue;
        }

        int file_count = atoi(fcount_str);

        Word *w_node = malloc(sizeof(Word));
        if (w_node == NULL)
        {
            return Index_List;
        }

        strncpy(w_node->word, word_str, WORD_SIZE - 1);
        w_node->word[WORD_SIZE - 1] = '\0';
        w_node->file_count = file_count;
        w_node->sub_link = NULL;
        w_node->link = NULL;

        /* Attach each (filename, word_count) pair as a SubNode */
        SubNode *sub_head = NULL;
        SubNode *sub_tail = NULL;

        for (int i = 0; i < file_count; i++)
        {
            char *fname_str = strtok(NULL, ";");
            char *wcount_str = strtok(NULL, ";");

            if (fname_str == NULL || strcmp(fname_str, "#") == 0 || wcount_str == NULL)
            {
                break;
            }

            SubNode *s_node = malloc(sizeof(SubNode));
            if (s_node == NULL)
            {
                free(w_node);
                return Index_List;
            }

            strncpy(s_node->filename, fname_str, FILE_NAME_SIZE - 1);
            s_node->filename[FILE_NAME_SIZE - 1] = '\0';
            s_node->word_count = atoi(wcount_str);
            s_node->link = NULL;

            if (sub_head == NULL)
            {
                sub_head = s_node;
                sub_tail = s_node;
            }
            else
            {
                sub_tail->link = s_node;
                sub_tail = s_node;
            }
        }

        w_node->sub_link = sub_head;
        Index_List = insert_word_sorted(Index_List, w_node);
    }

    return Index_List;
}
