/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 14:15:06 IST
*File           :store_word.c
*Title          :To store the words one by one
*Description    :This function process word by word and stores it in the data base.
****************************************************************************************************************************************************/
#include "inverted_search.h"

int store_word(char *word, char *filename, Word *HT_arr[]) {
    // 1. Find the hash index based on the first character
    int index;
    char first_char = tolower(word[0]);

    if (first_char >= 'a' && first_char <= 'z') {
        index = first_char - 'a'; // 0 to 25 for a-z
    } else {
        index = 26; // Non-alphabetic characters
    }

    // 2. Check if the main list at this index is empty
    if (HT_arr[index] == NULL) {
        // Create new main node
        Word *new_word_node = malloc(sizeof(Word));
        if (new_word_node == NULL) return FAILURE;

        strcpy(new_word_node->word, word);
        new_word_node->file_count = 1;
        new_word_node->link = NULL;

        // Create new sub node for the file
        SubNode *new_sub_node = malloc(sizeof(SubNode));
        if (new_sub_node == NULL) return FAILURE;

        strcpy(new_sub_node->filename, filename);
        new_sub_node->word_count = 1;
        new_sub_node->link = NULL;

        new_word_node->sub_link = new_sub_node;
        HT_arr[index] = new_word_node;
        return SUCCESS;
    }

    // 3. Traverse the main list to find or insert the word in sorted order
    Word *prev = NULL;
    Word *curr = HT_arr[index];

    while (curr != NULL && strcmp(curr->word, word) < 0) {
        prev = curr;
        curr = curr->link;
    }

    // If word already exists
    if (curr != NULL && strcmp(curr->word, word) == 0) {
        // Check sub-node list for the filename
        SubNode *sub_prev = NULL;
        SubNode *sub_curr = curr->sub_link;

        while (sub_curr != NULL) {
            if (strcmp(sub_curr->filename, filename) == 0) {
                sub_curr->word_count++; // Increment frequency if file matches
                return SUCCESS;
            }
            sub_prev = sub_curr;
            sub_curr = sub_curr->link;
        }

        // If word exists but filename is new to this word
        SubNode *new_sub_node = malloc(sizeof(SubNode));
        if (new_sub_node == NULL) return FAILURE;

        strcpy(new_sub_node->filename, filename);
        new_sub_node->word_count = 1;
        new_sub_node->link = NULL;

        sub_prev->link = new_sub_node;
        curr->file_count++;
        return SUCCESS;
    }

    // If word does not exist, insert new main node in sorted order
    Word *new_word_node = malloc(sizeof(Word));
    if (new_word_node == NULL) return FAILURE;

    strcpy(new_word_node->word, word);
    new_word_node->file_count = 1;
    new_word_node->link = NULL;

    SubNode *new_sub_node = malloc(sizeof(SubNode));
    if (new_sub_node == NULL) return FAILURE;

    strcpy(new_sub_node->filename, filename);
    new_sub_node->word_count = 1;
    new_sub_node->link = NULL;

    new_word_node->sub_link = new_sub_node;

    if (prev == NULL) {
        // Insert at the beginning of the bucket
        new_word_node->link = HT_arr[index];
        HT_arr[index] = new_word_node;
    } else {
        // Insert in between or at the end
        new_word_node->link = prev->link;
        prev->link = new_word_node;
    }

    return SUCCESS;
}