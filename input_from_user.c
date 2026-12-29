/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 14:20:10 IST
*File           :input_from_user.c
*Title          :To read the input from the user.
*Description    :The search phase is going to begin. To search, collect the user input text. It should be
		:stored in a character string.
****************************************************************************************************************************************************/
#include "inverted_search.h"


char* input_from_user(char *str)
{
    if (str == NULL)
    {
        return NULL;
    }

    printf("Enter the search query: ");

    /* Consume any leftover newline from a prior scanf("%d", ...) */
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }

    if (fgets(str, LINE_SIZE, stdin) == NULL)
    {
        str[0] = '\0';
        return NULL;
    }

    /* Strip trailing newline */
    str[strcspn(str, "\r\n")] = '\0';
    return str;
}