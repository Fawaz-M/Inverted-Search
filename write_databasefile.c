/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 14:20:10 IST
*File           :write_datbasefile.c
*Title          :Saves the details into the file
*Description    :All the files are opened and read. Words are listed. Now this list is to be stored. 
		:For this a new file “DatabaseFile” is created and opened in write mode. 
		:Now the words along with filelist (each node contents) are written to the Database file. 
		:In the file also the word should be written in sorted order. 
		:After that the file is closed properly.
****************************************************************************************************************************************************/
#include "inverted_search.h"

void write_databasefile(Word *wordlist, FILE *databasefile)
{
    Word *temp = wordlist;
    while (temp != NULL)
    {
        fprintf(databasefile, "%s;%d;", temp->word, temp->file_count);

        SubNode *sub_temp = temp->sub_link;
        while (sub_temp != NULL)
        {
            fprintf(databasefile, "%s;%d;", sub_temp->filename, sub_temp->word_count);
            sub_temp = sub_temp->link;
        }

        fprintf(databasefile, "#\n");
        temp = temp->link;
    }
}

int save_database(Word *HT_arr[], char *backup_file)
{
    FILE *fp = fopen(backup_file, "w");
    if (fp == NULL)
    {
        printf("INFO: Error opening file for saving database.\n");
        return FAILURE;
    }

    for (int i = 0; i < 27; i++)
    {
        if (HT_arr[i] != NULL)
        {
            fprintf(fp, "#%d;\n", i);
            write_databasefile(HT_arr[i], fp);
        }
    }

    fclose(fp);
    printf("Database is saved\n");
    return SUCCESS;
}