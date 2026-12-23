#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void set_wiki_language(const char *wiki_language, char* path_main_page_absolute, char* main_page_content)
{
    int language_string_length = 40;
    char language_substring[19] = "<html lang = \"en\">";
    char *language_substring_ptr = strstr(main_page_content, language_substring);
    char *language_string = malloc(language_string_length * sizeof(char));
    snprintf(language_string, language_string_length, "<html lang = \"%s\">", wiki_language);
    size_t size = strlen(language_string);
    size_t old_size = strlen(language_substring);
    if (size != old_size)
    {
        memmove(language_substring_ptr + size, language_substring_ptr + old_size, strlen(language_substring_ptr + old_size) + 1);
    }
    memcpy(language_substring_ptr, language_string, size);
    FILE *main_page = fopen(path_main_page_absolute, "w");
    if (!main_page)
    {
        fprintf(stderr, "set_wiki_language: cannot open page %s\n", path_main_page_absolute);
    }
    if(main_page)
    {
        fputs(main_page_content, main_page);
        fclose(main_page);
    }
    free(language_string);
}