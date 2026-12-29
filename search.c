/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 15:56:15 IST
*File           :search.c
*Title          :To search the words.
*Description    :Each word is now used to search in the linkedlist. The word has to be compared with
		:each word in the linked list. When found, the file details can be retrieved. Since the
		:linkedlist is in sorted order, the complexity of searching the word in the complete list
		:can be avoided. While string comparison, if the word in linkedlist is greater than the
		:word to be search, it shows the word doesnt exists in the list,
****************************************************************************************************************************************************/
#include "inverted_search.h"

static File* add_or_increment_match(File *output_list, const char *filename, int weight)
{
    File *curr = output_list;
    while (curr != NULL)
    {
        if (strcmp(curr->filename, filename) == 0)
        {
            curr->count += weight;
            return output_list;
        }
        curr = curr->next;
    }

    File *new_entry = malloc(sizeof(File));
    if (new_entry == NULL)
    {
        return output_list;
    }

    new_entry->filename = malloc(strlen(filename) + 1);
    if (new_entry->filename == NULL)
    {
        free(new_entry);
        return output_list;
    }

    strcpy(new_entry->filename, filename);
    new_entry->count = weight;
    new_entry->next = output_list;
    return new_entry;
}

File* Search(char *word, Word *IndexList, File *Output_list)
{
    if (word == NULL || word[0] == '\0')
    {
        return Output_list;
    }

    Word *curr = IndexList;
    while (curr != NULL)
    {
        int cmp = strcmp(curr->word, word);

        if (cmp == 0)
        {
            /* Word found: traverse sub-nodes and weight matches by word frequency */
            SubNode *sub = curr->sub_link;
            while (sub != NULL)
            {
                Output_list = add_or_increment_match(Output_list, sub->filename, sub->word_count);
                sub = sub->link;
            }
            break;
        }
        else if (cmp > 0)
        {
            /* Since the list is sorted, no later node can match */
            break;
        }

        curr = curr->link;
    }

    return Output_list;
}

int search(char *word, Word *HT_arr[])
{
    if (word == NULL || word[0] == '\0')
    {
        printf("INFO: Empty search word.\n");
        return FAILURE;
    }

    int index;
    char first_char = (char)tolower((unsigned char)word[0]);
    if (first_char >= 'a' && first_char <= 'z')
    {
        index = first_char - 'a';
    }
    else
    {
        index = 26;
    }

    File *output_list = Search(word, HT_arr[index], NULL);
    display_output(output_list);

    /* Free temporary output nodes */
    while (output_list != NULL)
    {
        File *next = output_list->next;
        free(output_list->filename);
        free(output_list);
        output_list = next;
    }

    return SUCCESS;
}