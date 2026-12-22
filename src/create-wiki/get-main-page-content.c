#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
char *get_main_page_content(char *wiki_name, char *wiki_language, char *path_template, char* path_main_page_absolute)
{
    int character;
    int main_page_content_length = 250;
    size_t position = 0;
    char *main_page_content = malloc(main_page_content_length * sizeof(char));
    FILE *main_page = fopen(path_main_page_absolute, "r");
    if (!main_page)
    {
        fprintf(stderr, "get_main_page_content: cannot open page %s\n", path_main_page_absolute);
        free(main_page_content);
    }
    while ((character = fgetc(main_page)) != EOF)
    {
        main_page_content[position] = (char)character;
        position++;
    }
    fclose(main_page);
    main_page_content[position] = '\0';
    return main_page_content;
}