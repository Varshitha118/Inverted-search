#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SIZE 28

//Sub Node
typedef struct subnode
{
    char filename[50];
    int word_count;
    struct subnode *next;
} subnode;

//Main Node 
typedef struct mainnode
{
    char word[50];
    int file_count;
    subnode *sub_link;
    struct mainnode *next;
} mainnode;

// Hash Table
typedef struct HT_arr
{
    int index;
    mainnode *next;
} HT_arr;

typedef struct slist
{
    char filename[50];
    struct slist *next;
} slist;

extern mainnode *hash_table[SIZE];
// -------- Function Declarations --------

// insert file
int insert_file(char file_list[][50], int *file_count);

// validation
int validate(int argc, char *argv[], char file_list[][50], int *file_count);

int get_index(char *word);

// create database
void create_database(HT_arr ht[], char file_list[][50], int file_count);

// insert word
void insert_word(HT_arr ht[], char *word, char *filename);

//checking file exist or not
int is_file_already_indexed(HT_arr ht[], char *filename);

// display database
void display_database(HT_arr ht[]);

// search
void search_word(HT_arr ht[], char *word);

// save database
void save_database(HT_arr ht[]);

// update database
int update_database(HT_arr ht[], char *filename, slist **updated_head);

#endif