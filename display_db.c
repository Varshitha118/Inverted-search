#include "inverted_search.h"

#include "inverted_search.h"

void display_database(HT_arr ht[])
{
    printf("\n---------------------------------------------------------------------\n");
    printf("%-6s  %-15s%-12s   %-20s %-10s\n", 
        "Index", "Word", "FileCount", "FileName", "WordCount");
    printf("---------------------------------------------------------------------\n");

    for (int i = 0; i < SIZE; i++) // loop through hash table indices
    {
        if (ht[i].next != NULL) // check if index has any data
        {
            mainnode *m = ht[i].next; // point to first main node (word node)

            while (m != NULL) // traverse all main nodes in this index
            {
                subnode *s = m->sub_link; // point to subnode list

                int flag = 1; // flag to print main data only once

                while (s != NULL) // traverse all subnodes
                {
                    if(flag) // first file entry for this word
                    {
                        printf("%d\t%s\t\t%d\t\t%s\t\t\t%d\n", 
                               i, m->word, m->file_count, s->filename, s->word_count); 
                        flag = 0; // reset flag after first print
                    }
                    else // remaining file entries
                    {
                        printf("\t\t\t\t\t%s\t\t\t%d\n", 
                               s->filename, s->word_count); // print only file info
                    }
                    s = s->next; // move to next subnode
                }

                printf("\n"); 
                m = m->next; // move to next main node
            }
        }
    }
}