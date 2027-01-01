#include "inverted_search.h"

void display_database(const inverted_index *index)
{
    int i, found = 0;
    printf("\n================ INVERTED INDEX ================\n");
    printf("%-6s %-20s %-12s %-24s %s\n", "Index", "Word", "File count", "File name", "Word count");
    for (i = 0; i < HASH_SIZE; ++i)
    {
        main_node *m;
        for (m = index->table[i]; m != NULL; m = m->link)
        {
            sub_node *s;
            for (s = m->sub_link; s != NULL; s = s->link)
            {
                printf("%-6d %-20s %-12u %-24s %u\n", i, m->word, m->file_count, s->file_name, s->word_count);
                found = 1;
            }
        }
    }
    if (!found)
        printf("Database is empty.\n");
    printf("=================================================\n");
}
