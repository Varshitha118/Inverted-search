#include "inverted_search.h"

int get_index(char *word)
{
    if (word == NULL || word[0] == '\0') // safety check
        return 27; // special index

    char ch = word[0]; // first character

    if (isalpha(ch)) // a-z or A-Z
        return tolower(ch) - 'a';

    else if (isdigit(ch)) // 0-9
        return 26;

    else
        return 27; // ALL special characters 
}

int insert_file(char file_list[][50], int *file_count)
{
    char filename[50]; // buffer to store filename

    printf("Enter file name: ");
    scanf("%s", filename); // read filename from user

    FILE *fp = fopen(filename, "r"); // open file in read mode

    if (fp == NULL) // check if file exists
    {
        printf("ERROR: File %s not found\n", filename);
        return 0; // return failure
    }

    // check for duplicate file
    for (int i = 0; i < *file_count; i++)
    {
        if (strcmp(file_list[i], filename) == 0) // compare filenames
        {
            printf("File already exists\n");
            fclose(fp); 
            return 0; // duplicate found
        }
    }

    strcpy(file_list[*file_count], filename); // store filename in list
    (*file_count)++; // increment file count

    printf("SUCCESS: File %s added\n", filename);

    fclose(fp); // close file
    return 1; // return success
}

void insert_word(HT_arr ht[], char *word, char *filename)
{
    if (word == NULL || word[0] == '\0') // skip empty or invalid word
        return;

    int index = get_index(word); // get hash index based on first character

    if (index < 0 || index >= SIZE) // check for valid index range
        return;

    mainnode *m = ht[index].next; // point to first mainnode in index

    // search if word already exists
    while (m != NULL) // traverse mainnode list
    {
        if (strcmp(m->word, word) == 0) // if word matches
        {
            subnode *s = m->sub_link; // point to subnode list

            // check if file already exists for this word
            while (s != NULL) // traverse subnodes
            {
                if (strcmp(s->filename, filename) == 0) // file match
                {
                    s->word_count++; // increment word count
                    return; // exit function
                }
                s = s->next; // move to next subnode
            }

            // file not found → create new subnode
            subnode *new_sub = malloc(sizeof(subnode)); // allocate memory

            if (new_sub == NULL) // check malloc failure
                return;

            strcpy(new_sub->filename, filename); // store filename
            new_sub->word_count = 1; // initialize count
            new_sub->next = m->sub_link; // insert at beginning of subnode list
            m->sub_link = new_sub; // update subnode link

            m->file_count++; // increment file count for this word
            return; // exit after insertion
        }

        m = m->next; // move to next mainnode
    }

    //word not found → create new mainnode
    mainnode *new_main = malloc(sizeof(mainnode)); // allocate memory

    if (new_main == NULL) // check malloc failure
        return;

    strcpy(new_main->word, word); // store word
    new_main->file_count = 1; // initialize file count

    // create first subnode for this word
    subnode *new_sub = malloc(sizeof(subnode)); // allocate memory

    if (new_sub == NULL) // check malloc failure
    {
        free(new_main); // free mainnode to avoid memory leak
        return;
    }

    strcpy(new_sub->filename, filename); // store filename
    new_sub->word_count = 1; // initialize count
    new_sub->next = NULL; // no next node

    new_main->sub_link = new_sub; // link subnode to mainnode

    // insert mainnode at beginning of index list
    new_main->next = ht[index].next; // link to existing list
    ht[index].next = new_main; // update hash table
}

int is_file_already_indexed(HT_arr ht[], char *filename)
{
    for (int i = 0; i < SIZE; i++) // loop through all hash table indices
    {
        mainnode *m = ht[i].next; // point to first mainnode

        while (m) // traverse all mainnodes (words)
        {
            subnode *s = m->sub_link; // point to subnode list (files)

            while (s) // traverse all subnodes
            {
                if (strcmp(s->filename, filename) == 0) // check if filename matches
                {
                    return 1; // file already exists in database
                }
                s = s->next; // move to next subnode
            }
            m = m->next; // move to next mainnode
        }
    }
    return 0; // file not found in entire database
}
int validate(int argc, char *argv[], char file_list[][50], int *file_count)
{
    if (argc < 2)
    {
        printf("No files provided\n");
        return 0;
    }

    for (int i = 1; i < argc; i++)
    {
        /* Check extension */
        char *ext = strrchr(argv[i], '.');

        if (ext == NULL || strcmp(ext, ".txt") != 0)
        {
            printf("File %s is not a .txt file\n", argv[i]);
            continue;
        }

        /* Check duplicate */
        int duplicate = 0;

        for (int j = 0; j < *file_count; j++)
        {
            if (strcmp(file_list[j], argv[i]) == 0)
            {
                printf("File %s is duplicate\n", argv[i]);
                duplicate = 1;
                break;
            }
        }

        if (duplicate)
            continue;

        /* Check file existence */
        FILE *fp = fopen(argv[i], "r");

        if (fp == NULL)
        {
            printf("File %s not found\n", argv[i]);
            continue;
        }

        /* Check empty file */
        fseek(fp, 0, SEEK_END);

        if (ftell(fp) == 0)
        {
            printf("File %s is empty\n", argv[i]);
            fclose(fp);
            continue;
        }

        fclose(fp);

        strcpy(file_list[*file_count], argv[i]);
        (*file_count)++;

        printf("File %s validated successfully\n", argv[i]);
    }

    return (*file_count > 0);
}