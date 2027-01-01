#include "inverted_search.h"
#include <ctype.h>
#include <string.h>

int search_word(const inverted_index *index, const char *input_word)
{
    char word[WORD_SIZE];
    size_t i;
    unsigned int bucket;
    main_node *m;

    if (index == NULL || input_word == NULL || input_word[0] == '\0')
        return 0;
    if (strlen(input_word) >= sizeof(word))
    {
        printf("Search word is too long.\n");
        return 0;
    }
    strcpy(word, input_word);
    for (i = 0; word[i] != '\0'; ++i)
        word[i] = (char)tolower((unsigned char)word[i]);
    bucket = isalpha((unsigned char)word[0]) ? (unsigned int)(word[0] - 'a') : 26U;

    for (m = index->table[bucket]; m != NULL; m = m->link)
    {
        if (strcmp(m->word, word) == 0)
        {
            sub_node *s;
            printf("Word: %s\nFiles found: %u\n", m->word, m->file_count);
            printf("%-30s %s\n", "File name", "Word count");
            for (s = m->sub_link; s != NULL; s = s->link)
                printf("%-30s %u\n", s->file_name, s->word_count);
            return 1;
        }
    }
    printf("Word '%s' not found.\n", word);
    return 0;
}
