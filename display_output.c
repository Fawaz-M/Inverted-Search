/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 16:06:15 IST
*File           :display_output.c
*Title          :To display  the results.
*Description    :When all the words are searched the ouput list is formed. In this the file with max count
		:(representing maximum word match ) can be selected and displayed. For advanced searched,
		:(weightage of words stored in database linkedlist) can also be used. So the results will be more
		:accurate.
****************************************************************************************************************************************************/
#include "inverted_search.h"

void display_output(File *Output_list)
{
    if (Output_list == NULL)
    {
        printf("No matching files found.\n");
        return;
    }

    /* Sort output list in descending order of match count */
    for (File *i = Output_list; i != NULL; i = i->next)
    {
        for (File *j = i->next; j != NULL; j = j->next)
        {
            if (j->count > i->count)
            {
                char *tmp_name = i->filename;
                int tmp_count = i->count;

                i->filename = j->filename;
                i->count = j->count;

                j->filename = tmp_name;
                j->count = tmp_count;
            }
        }
    }

    printf("\nSearch Results (ranked by matches):\n");
    int rank = 1;
    for (File *curr = Output_list; curr != NULL; curr = curr->next)
    {
        printf("%d. %s - %d match(es)\n", rank++, curr->filename, curr->count);
    }
}