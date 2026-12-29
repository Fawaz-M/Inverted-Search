/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 15:20:15 IST
*File           :string_token.c
*Title          :To generate the tokens.
*Description    :The character string can be tokenized into words . It can be done in the same way, the file is
		:parsed. The non-alphabetic characters can be used as the delimiter.
****************************************************************************************************************************************************/
#include "inverted_search.h"

char* string_token(char *input_string)
{
    static char *cursor = NULL;
    static char token[WORD_SIZE];

    if (input_string != NULL)
    {
        cursor = input_string;
    }

    if (cursor == NULL || *cursor == '\0')
    {
        return NULL;
    }

    /* Skip non-alphabetic delimiters */
    while (*cursor != '\0' && !isalpha((unsigned char)*cursor))
    {
        cursor++;
    }

    if (*cursor == '\0')
    {
        return NULL;
    }

    /* Collect alphabetic characters into token */
    int i = 0;
    while (*cursor != '\0' && isalpha((unsigned char)*cursor))
    {
        if (i < WORD_SIZE - 1)
        {
            token[i++] = *cursor;
        }
        cursor++;
    }
    token[i] = '\0';

    return token;
}
