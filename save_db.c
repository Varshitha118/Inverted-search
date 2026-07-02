#include "inverted_search.h"

void save_database(HT_arr ht[])
{
    char bkp_f[50]; // backup file name

    printf("Enter backup filename: ");
    scanf("%s", bkp_f); // read backup file name

    // validate .txt file
    if (strstr(bkp_f, ".txt") == NULL)
    {
        printf("File must be .txt\n"); // invalid format
        return;
    }

    FILE *fp = fopen(bkp_f, "w"); // open file in write mode

    if (fp == NULL) // check if file opened
    {
        printf("ERROR: Unable to open file\n");
        return;
    }

    int data_found = 0; // flag to check if any data exists

    // loop through entire hash table
    for (int i = 0; i < SIZE; i++)
    {
        if (ht[i].next != NULL) // check if index has data
        {
            mainnode *m = ht[i].next; // pointer to mainnode

            while (m != NULL) // traverse all words
            {
                subnode *s = m->sub_link; // pointer to subnodes

                // write mainnode data (index, word, file_count)
                fprintf(fp, "#%d;%s;%d;", i, m->word, m->file_count);

                // write all subnodes (all files for that word)
                while (s != NULL)
                {
                    fprintf(fp, "%s;%d;", s->filename, s->word_count); // write filename and count
                    s = s->next; // move to next subnode
                }

                fprintf(fp, "#\n"); 

                data_found = 1; // data exists

                m = m->next; // move to next mainnode
            }
        }
    }

    fclose(fp); // close file

    if (data_found)
    {
        printf("DATABASE SAVED SUCCESSFULLY in %s\n", bkp_f); // success message
    }
    else
    {
        printf("No data to save\n");
    }
}