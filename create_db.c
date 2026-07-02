#include "inverted_search.h"

void create_database(HT_arr ht[], char file_list[][50], int file_count)
{
    char word[50]; // buffer to store each word from file

    for (int i = 0; i < file_count; i++)
    {
        //check file is already present or not
        if (is_file_already_indexed(ht, file_list[i]))
        {
            printf(" %s already exists\n", file_list[i]);
            continue;
        }

        FILE *fp = fopen(file_list[i], "r"); // open file in read mode

        if (fp == NULL) // check if file opened successfully
        {
            printf("ERROR: Unable to open file %s\n", file_list[i]); // print error message
            continue;
        }

        while (fscanf(fp, "%s", word) != EOF) // read words one by one
        {
            if (word[0] == '\0') // skip empty word
            continue;

            insert_word(ht, word, file_list[i]); // insert word into hash table
        }

        printf("SUCCESS: Created file %s\n", file_list[i]); 

        fclose(fp); // close the file
    }

    printf("\nDATABASE CREATED SUCCESSFULLY\n"); //success message
}