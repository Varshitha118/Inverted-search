#include "inverted_search.h"

void search_word(HT_arr ht[], char *word)
{
    // convert input word to lowercase
    for (int i = 0; word[i]; i++)
    {
        word[i] = tolower(word[i]); // normalize case for comparison
    }

    int index = get_index(word); // get index for the word

    printf("\n---------------------------------------------------------------------\n");
    printf("%-6s  %-15s%-12s     %-20s %-10s\n", 
        "Index", "Word", "FileCount", "FileName", "WordCount");
    printf("---------------------------------------------------------------------\n");

    for (int i = 0; i < SIZE; i++) // loop through entire hash table
    {
        if (ht[i].next != NULL) // check if index has data
        {
            mainnode *m = ht[i].next; // pointer to mainnode list

            while (m != NULL) // traverse all words
            {
                subnode *s = m->sub_link; // pointer to subnode list

                if (strcmp(m->word, word) == 0) // check if word matches
                {
                    int flag = 1; // print main details only once

                    while (s != NULL) // traverse subnodes
                    {
                        if(flag) // first occurrence
                        {
                            printf("%d\t%s\t\t%d\t\t%s\t\t\t%d\n", 
                               i, m->word, m->file_count, s->filename, s->word_count); 
                            flag = 0; // reset flag
                        }
                        else 
                        {
                            printf("\t\t\t\t\t%s\t\t\t%d\n", 
                               s->filename, s->word_count); // print only file info
                        }
                        s = s->next; // move to next subnode
                    }
                }

                printf("\n");
                m = m->next; // move to next mainnode
            }
        }
    }

    return;

    printf("Word not found\n");
}