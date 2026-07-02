/*Documentation
Description : Inverted search is a technique used in data structures to map words to the locations where they appear.
--> it is commonly used in search engines to quickly find all documents containing a given word by using an inverted index.
Name : Varshitha H K
Date : 
Code name : Inverted Search
*/
#include "inverted_search.h"

#define NONE 0      
#define UPDATED 1  
#define CREATED 2   

int main(int argc, char *argv[])
{
    HT_arr ht[SIZE]; // hash table array

    char file_list[20][50]; // store list of input files
    int file_count = 0;    // number of files
    int choice;  
    char word[50];      // buffer for search word
    slist *head = NULL; // linked list for update 
    char filename[50];  // filename for update

    int state = NONE; // track current state

    // Initialize Hash Table
    for (int i = 0; i < SIZE; i++)
    {
        ht[i].index = i; // assign index
        ht[i].next = NULL; // initialize linked list as empty
    }

    // Validate Files from command line
    if (validate(argc, argv, file_list, &file_count) == 0)
    {
        printf("Validation Failed\n"); // error if no valid files
        return 0;
    }

    printf("Files validated successfully\n"); // success message

    while (1)
    {
        printf("\n------ MENU ------\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Word\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf("------------------\n");

        printf("Enter your choice: ");
        scanf("%d", &choice); // read user choice

        switch (choice)
        {
            // CREATE DATABASE
            case 1:
                if (state == CREATED) // prevent duplicate creation
                {
                    printf("ERROR: Create already done.\n");
                    break;
                }

                create_database(ht, file_list, file_count); // create database
                state = CREATED; // update state
                break;

            // DISPLAY DATABASE
            case 2:
                if (state != CREATED) // ensure database exists
                {
                    printf("ERROR: Create database first.\n");
                    break;
                }

                display_database(ht); // display contents
                break;

            // SEARCH WORD
            case 3:
                if (state != CREATED) // ensure database exists
                {
                    printf("ERROR: Create database first.\n");
                    break;
                }

                printf("Enter word to search: ");
                scanf("%s", word); // read search word
                search_word(ht, word); // perform search
                break;

            // SAVE DATABASE
            case 4:
                if (state != CREATED) // ensure database exists
                {
                    printf("ERROR: Create database first.\n");
                    break;
                }

                save_database(ht); // save database to file
                break;

            // UPDATE DATABASE
            case 5:
                if (state == UPDATED) // prevent multiple updates
                {
                    printf("ERROR: Update already done.\n");
                    break;
                }

                if (state == CREATED) // prevent update after creation
                {
                    printf("ERROR: Cannot update after create.\n");
                    break;
                }

                printf("Enter file name to update: ");
                scanf("%s", filename); // read filename

                if (update_database(ht, filename, &head)) // update database
                {
                    state = UPDATED; // update state
                }
                break;

            // EXIT PROGRAM
            case 6:
                printf("Exiting...\n");
                return 0; 

            default:
                printf("Invalid choice\n"); //wrong input
        }
    }

    return 0; 
}