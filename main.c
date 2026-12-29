

#include "inverted_search.h"

int update_database(FileNode **file_head, Word *HT_arr[], char *filename)
{
    if (filename == NULL || filename[0] == '\0')
    {
        printf("ERROR: Invalid filename.\n");
        return FAILURE;
    }

    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("ERROR: Could not open backup file '%s'.\n", filename);
        return FAILURE;
    }

    int current_index = -1;
    int loaded_words = 0;
    char line[1024];

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        /* Strip trailing newline / carriage return / spaces */
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0')
        {
            continue;
        }

        /* Bucket header line: e.g. #7; */
        if (line[0] == '#')
        {
            current_index = atoi(line + 1);
            continue;
        }

        if (current_index < 0 || current_index >= 27)
        {
            continue;
        }

        /* Word entry line: word;file_count;file1;count1;...;# */
        char *saveptr = NULL;
        char *word_str = strtok_r(line, ";", &saveptr);
        char *fcount_str = strtok_r(NULL, ";", &saveptr);
        if (word_str == NULL || word_str[0] == '\0' || word_str[0] == '#' || fcount_str == NULL)
        {
            continue;
        }

        int file_count = atoi(fcount_str);
        if (file_count <= 0)
        {
            continue;
        }

        Word *word_node = malloc(sizeof(Word));
        if (word_node == NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        strcpy(word_node->word, word_str);
        word_node->file_count = file_count;
        word_node->sub_link = NULL;
        word_node->link = NULL;

        SubNode *sub_head = NULL;
        SubNode *sub_tail = NULL;

        for (int i = 0; i < file_count; i++)
        {
            char *fname = strtok_r(NULL, ";", &saveptr);
            char *wcount_str = strtok_r(NULL, ";", &saveptr);
            if (fname == NULL || wcount_str == NULL)
            {
                break;
            }

            SubNode *sub = malloc(sizeof(SubNode));
            if (sub == NULL)
            {
                break;
            }

            strcpy(sub->filename, fname);
            sub->word_count = atoi(wcount_str);
            sub->link = NULL;

            if (sub_head == NULL)
            {
                sub_head = sub;
                sub_tail = sub;
            }
            else
            {
                sub_tail->link = sub;
                sub_tail = sub;
            }

            if (file_head != NULL)
            {
                insert_at_last(file_head, fname);
            }
        }

        word_node->sub_link = sub_head;

        /* Insert word_node into HT_arr[current_index] in sorted order if not present */
        Word *curr = HT_arr[current_index];
        Word *prev = NULL;
        while (curr != NULL && strcmp(curr->word, word_node->word) < 0)
        {
            prev = curr;
            curr = curr->link;
        }

        if (curr != NULL && strcmp(curr->word, word_node->word) == 0)
        {
            while (sub_head != NULL)
            {
                SubNode *next_sub = sub_head->link;
                free(sub_head);
                sub_head = next_sub;
            }
            free(word_node);
        }
        else
        {
            word_node->link = curr;
            if (prev == NULL)
            {
                HT_arr[current_index] = word_node;
            }
            else
            {
                prev->link = word_node;
            }
            loaded_words++;
        }
    }

    fclose(fp);
    printf("SUCCESS: Database updated from '%s' (%d word entries loaded).\n", filename, loaded_words);
    return SUCCESS;
}


int display_database(Word *HT_arr[]) {
    int empty = 1;
    for (int i = 0; i < 27; i++) {
        Word *temp = HT_arr[i];
        while (temp != NULL) {
            empty = 0;
            printf("[%d] [%s] %d file/s:", i, temp->word, temp->file_count);
            SubNode *sub = temp->sub_link;
            while (sub != NULL) {
                printf(" File: %s %d", sub->filename, sub->word_count);
                sub = sub->link;
            }
            printf("\n");
            temp = temp->link;
        }
    }
    if (empty) {
        printf("INFO: Database is empty.\n");
    }
    return SUCCESS;
}


int read_and_validate_args(int argc, char *filename, FileNode **file_head) 
{
    char *ext = strrchr(filename, '.');
    if (ext == NULL || strcmp(ext, ".txt") != 0) {
        printf("INFO: File %s is not a .txt file. Skipping.\n", filename);
        return FAILURE;
    }

    // Check if file exists and can be opened[cite: 18]
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("INFO: File %s does not exist or cannot be opened. Skipping.\n", filename);
        return FILE_NOT_AVAILABLE;
    }

    // Check if file is empty[cite: 18]
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) == 0) {
        printf("INFO: File %s is empty. Skipping.\n", filename);
        fclose(fp);
        return FILE_EMPTY;
    }
    fclose(fp);

    // Insert into File Linked List (avoiding duplicates)
    return insert_at_last(file_head, filename);
}

int insert_at_last(FileNode **file_head, char *filename) {
    FileNode *new_node = malloc(sizeof(FileNode));
    if (new_node == NULL) {
        return FAILURE;
    }
    strcpy(new_node->filename, filename);
    new_node->link = NULL;

    if (*file_head == NULL) {
        *file_head = new_node;
        return SUCCESS;
    }

    FileNode *temp = *file_head;
    while (temp->link != NULL) {
        if (strcmp(temp->filename, filename) == 0) {
            free(new_node);
            return DUPLICATE_FILE; // Duplicate file found
        }
        temp = temp->link;
    }

    if (strcmp(temp->filename, filename) == 0) {
        free(new_node);
        return DUPLICATE_FILE;
    }

    temp->link = new_node;
    return SUCCESS;
}



int main(int argc, char *argv[]) {
    // 1. Check if command line arguments are provided
    if (argc < 2) {
        printf("INFO: Insufficient arguments.\n");
        printf("Usage: ./a.out <file1.txt> <file2.txt> ...\n");
        return FAILURE;
    }

    FileNode *file_head = NULL;
    Word *HT_arr[27] = {NULL}; // Hash table array initialized to NULL (0-25 for a-z, 26 for non-alpha)[cite: 18, 19]

    // 2. Validate and insert each file into the file linked list
    for (int i = 1; i < argc; i++) {
        if (read_and_validate_args(argc, argv[i], &file_head) == SUCCESS) {
            printf("Successful: inserting file name: %s into file linked list\n", argv[i]);
        }
    }

    // If no valid files were added, exit
    if (file_head == NULL) {
        printf("ERROR: No valid files to process. Exiting.\n");
        return FAILURE;
    }

    // 3. Menu-Driven Loop
    int choice;
    char choice_char;
    char word[WORD_SIZE];
    char backup_file[FILE_NAME_SIZE];
    char update_file[FILE_NAME_SIZE];

    do {
        printf("\nSelect your choice among following options:\n");
        printf("1. Create DATABASE\n");
        printf("2. Display Database\n");
        printf("3. Update DATABASE\n");
        printf("4. Search\n");
        printf("5. Save Database\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (create_database(file_head, HT_arr) == SUCCESS) {
                    printf("SUCCESS: Database created successfully.\n");
                }
                break;

            case 2:
                display_database(HT_arr);
                break;

            case 3:
                printf("Enter the file name to update data: ");
                scanf("%49s", update_file);
                update_database(&file_head, HT_arr, update_file);
                break;

            case 4:
                printf("Enter the word you want to search: ");
                scanf("%49s", word);
                search(word, HT_arr);
                break;

            case 5:
                printf("Enter the file name to save database: ");
                scanf("%49s", backup_file);
                save_database(HT_arr, backup_file);
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

        printf("\nDo you want to continue ?\n");
        printf("Enter y/Y to continue and n/N to discontinue: ");
        scanf(" %c", &choice_char);

    } while (choice_char == 'y' || choice_char == 'Y');

    return SUCCESS;
}