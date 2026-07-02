#include "inverted_search.h"

int update_database(HT_arr ht[], char *filename, slist **updated_head)
{
    char *ext = strrchr(filename, '.'); // find file extension

    if (ext == NULL || strcmp(ext, ".txt") != 0) // validate .txt file
    {
        printf("ERROR: Only .txt files allowed\n");
        return 0; // return failure
    }

    FILE *fp = fopen(filename, "r"); // open file in read mode
    if (fp == NULL) // check if file exists
    {
        printf("ERROR: file not found\n");
        return 0;
    }

    fseek(fp, 0, SEEK_END); // move to end of file
    if (ftell(fp) == 0) // check if file is empty
    {
        printf("ERROR: file is empty\n");
        fclose(fp); // close file
        return 0;
    }
    rewind(fp); // move pointer back to beginning

    char line[200]; // buffer to store each line

    while (fgets(line, sizeof(line), fp)) // read file line by line
    {
        int index, file_count;
        char word[50], filename_local[50]; // buffers for word and filename
        int word_count; // count of word in file

        char *token = strtok(line, "#;"); // tokenize using delimiters
        if (!token) continue; // skip invalid line
        index = atoi(token); // get index

        token = strtok(NULL, "#;"); // get word
        if (!token) continue;
        strcpy(word, token);

        token = strtok(NULL, "#;"); // get file_count
        if (!token) continue;
        file_count = atoi(token);

        mainnode *new_main = malloc(sizeof(mainnode)); // create mainnode
        if (!new_main) return 0; // check malloc failure

        strcpy(new_main->word, word); // store word
        new_main->file_count = file_count; // store file count
        new_main->sub_link = NULL; // initialize subnode link
        new_main->next = NULL; // initialize next pointer

        subnode *last = NULL; // pointer to track last subnode

        for (int i = 0; i < file_count; i++) // loop for each file entry
        {
            token = strtok(NULL, "#;"); // get filename
            if (!token) break;
            strcpy(filename_local, token);

            token = strtok(NULL, "#;"); // get word_count
            if (!token) break;
            word_count = atoi(token);

            subnode *new_sub = malloc(sizeof(subnode)); // create subnode
            if (!new_sub) return 0; // check malloc failure

            strcpy(new_sub->filename, filename_local); // store filename
            new_sub->word_count = word_count; // store count
            new_sub->next = NULL; // initialize next pointer

            if (new_main->sub_link == NULL) // first subnode
            {
                new_main->sub_link = new_sub; // attach first node
                last = new_sub; // update last pointer
            }
            else // additional subnodes
            {
                last->next = new_sub; // link new node
                last = new_sub; // update last pointer
            }
        }

        new_main->next = ht[index].next; // insert mainnode at beginning
        ht[index].next = new_main; // update hash table
    }

    fclose(fp); // close file
    printf("DATABASE UPDATED SUCCESSFULLY\n"); // success message
    return 1; // return success
}