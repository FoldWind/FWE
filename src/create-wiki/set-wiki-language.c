#include <stdio.h>
#include <string.h>
#include <windows.h>
void set_wiki_language(const char *wiki_name, const char *wiki_language, char* path_main_page_absolute, char* path_env_absolute)
{
    int main_page_template_content_length = 250;
    char *main_page_template_content = malloc(main_page_template_content_length * sizeof(char));
    FILE *env = fopen(path_env_absolute, "r");
    if (!env)
    {
        fprintf(stderr, "set_wiki_language: cannot open env %s\n", path_env_absolute);
        free(main_page_template_content);
    }
    FILE *main_page = fopen(path_main_page_absolute, "w");
    if (!main_page)
    {
        fprintf(stderr, "set_wiki_language: cannot open page %s\n", path_main_page_absolute);
        free(main_page_template_content);
    }
    fclose(env);
    fclose(main_page);
}