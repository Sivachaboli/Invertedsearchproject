
#include "inverted_search.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

static unsigned int hash_word(const char *word)
{
    unsigned char first = (unsigned char)word[0];

    if (isalpha(first))
        return (unsigned int)(tolower(first) - 'a');

    return 26U;
}

static int insert_word(inverted_index *index, const char *word,
                       const char *file_name)
{
    unsigned int bucket = hash_word(word);
    main_node *main_temp = index->table[bucket];
    main_node *main_prev = NULL;
    sub_node *sub_temp;

    while (main_temp != NULL && strcmp(main_temp->word, word) != 0)
    {
        main_prev = main_temp;
        main_temp = main_temp->link;
    }

    if (main_temp == NULL)
    {
        main_temp = calloc(1, sizeof(*main_temp));
        if (main_temp == NULL)
            return 0;

        snprintf(main_temp->word, sizeof(main_temp->word), "%s", word);

        if (main_prev == NULL)
            index->table[bucket] = main_temp;
        else
            main_prev->link = main_temp;
    }

    sub_temp = main_temp->sub_link;

    while (sub_temp != NULL)
    {
        if (strcmp(sub_temp->file_name, file_name) == 0)
        {
            ++sub_temp->word_count;
            return 1;
        }
        sub_temp = sub_temp->link;
    }

    sub_temp = calloc(1, sizeof(*sub_temp));
    if (sub_temp == NULL)
        return 0;

    snprintf(sub_temp->file_name, sizeof(sub_temp->file_name), "%s", file_name);
    sub_temp->word_count = 1;
    sub_temp->link = main_temp->sub_link;
    main_temp->sub_link = sub_temp;
    ++main_temp->file_count;

    return 1;
}

int is_file_already_added(const inverted_index *index, const char *file_name)
{
    int i;

    for (i = 0; i < HASH_SIZE; ++i)
    {
        main_node *m = index->table[i];

        while (m != NULL)
        {
            sub_node *s = m->sub_link;

            while (s != NULL)
            {
                if (strcmp(s->file_name, file_name) == 0)
                    return 1;

                s = s->link;
            }

            m = m->link;
        }
    }

    return 0;
}

int add_file_to_database(inverted_index *index, const char *file_name)
{
    FILE *fp;
    char word[WORD_SIZE];
    int ch;
    size_t len = 0;

    if (index == NULL || file_name == NULL)
        return 0;

    if (is_file_already_added(index, file_name))
    {
        fprintf(stderr, "File '%s' is already present in the database.\n",
                file_name);
        return 0;
    }

    fp = fopen(file_name, "r");

    if (fp == NULL)
    {
        perror(file_name);
        return 0;
    }

    while ((ch = fgetc(fp)) != EOF)
    {
        if (!isspace((unsigned char)ch))
        {
            if (len < sizeof(word) - 1)
                word[len++] = (char)tolower((unsigned char)ch);
        }
        else if (len > 0)
        {
            word[len] = '\0';

            if (!insert_word(index, word, file_name))
            {
                fclose(fp);
                fprintf(stderr, "Memory allocation failed.\n");
                return 0;
            }

            len = 0;
        }
    }

    if (len > 0)
    {
        word[len] = '\0';

        if (!insert_word(index, word, file_name))
        {
            fclose(fp);
            fprintf(stderr, "Memory allocation failed.\n");
            return 0;
        }
    }

    if (ferror(fp))
    {
        fclose(fp);
        fprintf(stderr, "Error reading '%s'.\n", file_name);
        return 0;
    }

    fclose(fp);
    return 1;
}

int create_database(inverted_index *index, char *file_names[],
                    int file_count)
{
    int i, success = 0;

    for (i = 0; i < file_count; ++i)
    {
        if (add_file_to_database(index, file_names[i]))
        {
            printf("Indexed: %s\n", file_names[i]);
            ++success;
        }
    }

    return success;
}

void init_index(inverted_index *index)
{
    int i;

    for (i = 0; i < HASH_SIZE; ++i)
        index->table[i] = NULL;
}
