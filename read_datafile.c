/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 14:10:05 IST
*File           :read_datafile
*Title          :To process the files one by one
*Description    :Open the file “FileList” and read the names of the files. This is an iterative process which reads one file name from the 
		:FileList and open that file in read mode.
****************************************************************************************************************************************************/
#include "inverted_search.h"

Word* read_datafile(FILE *file, Word *wordlist[], char *filename)
{
    char word[WORD_SIZE];

    // Read words one by one from the file until End Of File (EOF)
    while (fscanf(file, "%49s", word) != EOF)
    {
        // Send each word, filename, and the hash table array to store_word
        store_word(word, filename, wordlist);
    }

    return *wordlist;
}