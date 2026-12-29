/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 14:04:05 IST
*File           :create_database.c
*Title          :To create the database
*Description    :The list of the files can be provided by storing all the file names in another file, FileList the names of the files which 
		:are to be documented are provided by this file. When a file is added or removed, FileList is changed accordingly.
		:So read the file names and start indexing.
****************************************************************************************************************************************************/
#include "inverted_search.h"

static int file_already_indexed(Word *HT_arr[], const char *filename)
{
    for (int i = 0; i < 27; i++)
    {
        Word *w = HT_arr[i];
        while (w != NULL)
        {
            SubNode *sub = w->sub_link;
            while (sub != NULL)
            {
                if (strcmp(sub->filename, filename) == 0)
                {
                    return 1;
                }
                sub = sub->link;
            }
            w = w->link;
        }
    }
    return 0;
}

int create_database(FileNode *file_head, Word *HT_arr[])
{
    if (file_head == NULL)
    {
        printf("INFO: No files found in the file list.\n");
        return FAILURE;
    }

    FileNode *temp = file_head;

    while (temp != NULL)
    {
        if (file_already_indexed(HT_arr, temp->filename))
        {
            printf("INFO: Skipping already indexed file: %s\n", temp->filename);
            temp = temp->link;
            continue;
        }

        FILE *fp = fopen(temp->filename, "r");
        if (fp == NULL)
        {
            printf("INFO: Unable to open file: %s\n", temp->filename);
            temp = temp->link;
            continue;
        }

        read_datafile(fp, HT_arr, temp->filename);

        fclose(fp);
        printf("Successful : Creation of DATABASE for file: %s\n", temp->filename);
        temp = temp->link;
    }

    return SUCCESS;
}