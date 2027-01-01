#include "inverted_search.h"
#include <stdlib.h>
#include <string.h>


int save_database(const inverted_index *index, const char *backup_file)
{
    FILE *fp = fopen(backup_file, "w");
    int i;

    if (fp == NULL)
    {
        perror(backup_file);
        return 0;
    }

    for (i = 0; i < HASH_SIZE; ++i)
    {
        main_node *m;

        for (m = index->table[i]; m != NULL; m = m->link)
        {
            sub_node *s;

            fprintf(fp, "# %d ; %s ; %u", i, m->word, m->file_count);

            for (s = m->sub_link; s != NULL; s = s->link)
            {
                fprintf(fp, " ; %s ; %u",
                        s->file_name, s->word_count);
            }

            fprintf(fp, " #\n");
        }
    }

    fclose(fp);

    printf("Database saved to '%s'.\n", backup_file);
    return 1;
}
void free_database(inverted_index *index)
{
    int i;

    for (i = 0; i < HASH_SIZE; ++i)
    {
        main_node *m = index->table[i];

        while (m != NULL)
        {
            main_node *next_m = m->link;
            sub_node *s = m->sub_link;

            while (s != NULL)
            {
                sub_node *next_s = s->link;
                free(s);
                s = next_s;
            }

            free(m);
            m = next_m;
        }

        index->table[i] = NULL;
    }
}