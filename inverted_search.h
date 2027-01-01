#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>

#define HASH_SIZE 27
#define WORD_SIZE 128
#define FILE_NAME_SIZE 256
#define DATABASE_FILE "save.txt"

typedef struct sub_node
{
    char file_name[FILE_NAME_SIZE];
    unsigned int word_count;
    struct sub_node *link;
} sub_node;

typedef struct main_node
{
    char word[WORD_SIZE];
    unsigned int file_count;
    sub_node *sub_link;
    struct main_node *link;
} main_node;

typedef struct
{
    main_node *table[HASH_SIZE];
} inverted_index;

void init_index(inverted_index *index);
int create_database(inverted_index *index, char *file_names[], int file_count);
int add_file_to_database(inverted_index *index, const char *file_name);
int search_word(const inverted_index *index, const char *word);
void display_database(const inverted_index *index);
int save_database(const inverted_index *index, const char *backup_file);
int load_database(inverted_index *index, const char *backup_file);
void free_database(inverted_index *index);
int is_file_already_added(const inverted_index *index, const char *file_name);

#endif
