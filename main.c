#include "inverted_search.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void show_menu(void)
{
    printf("\n========== INVERTED SEARCH MENU ==========\n");
    printf("1. Create database\n");
    printf("2. Display database\n");
    printf("3. Search\n");
    printf("4. Update database\n");
    printf("5. Save database\n");
    printf("6. Exit\n");
    printf("Enter choice: ");
}

int main(int argc, char *argv[])
{
    inverted_index index;
    int choice, created = 0;
    char input[FILE_NAME_SIZE];
    init_index(&index);

    if (argc < 2)
        printf("No startup files supplied. You can still load a saved database or add files.\n");
    else
        printf("%d startup file(s) supplied. Choose option 1 to index them.\n", argc - 1);

    for (;;)
    {
        show_menu();
        if (scanf("%d", &choice) != 1)
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Invalid menu input.\n");
            continue;
        }
        switch (choice)
        {
            case 1:
                if (argc < 2)
                    printf("No startup files. Run: ./a.out file1.txt file2.txt\n");
                else
                {
                    int added = create_database(&index, &argv[1], argc - 1);
                    created = created || added > 0;
                    printf("Successfully indexed %d file(s).\n", added);
                }
                break;
            case 2:
                display_database(&index);
                break;
            case 3:
                printf("Enter word to search: ");
                if (scanf("%127s", input) == 1)
                    search_word(&index, input);
                break;
            case 4:
                printf("Enter text file name to add: ");
                if (scanf("%255s", input) == 1)
                {
                    if (add_file_to_database(&index, input))
                    {
                        created = 1;
                        printf("Updated database with '%s'.\n", input);
                    }
                }
                break;
            case 5:
                printf("Backup file name (enter - for %s): ", DATABASE_FILE);
                if (scanf("%255s", input) != 1)
                    break;
                save_database(&index, strcmp(input, "-") == 0 ? DATABASE_FILE : input);
                break;
            case 6:
                free_database(&index);
                printf("Exiting inverted search.\n");
                return 0;
            default:
                printf("Choose a number from 1 to 6.\n");
        }
        (void)created;
    }
}
