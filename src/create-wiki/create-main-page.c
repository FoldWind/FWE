#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
void create_main_page(char *path_template, char* path_main_page_absolute)
{
    int main_page_template_content_length = 250;
    char *main_page_template_content = malloc(main_page_template_content_length * sizeof(char));
    FILE *main_page_template = fopen(path_template, "r");
    if (!main_page_template)
    {
        fprintf(stderr, "create_main_page: cannot open template %s\n", path_template);
        free(main_page_template_content);
    }
    FILE *main_page = fopen(path_main_page_absolute, "w");
    if (!main_page)
    {
        fprintf(stderr, "create_main_page: cannot create page %s\n", path_main_page_absolute);
        fclose(main_page_template);
        free(main_page_template_content);
    }
    while((fgets(main_page_template_content, main_page_template_content_length, main_page_template)) != NULL)
    {
        fputs(main_page_template_content, main_page);
    }
    fclose(main_page_template);
    fclose(main_page);
    free(main_page_template_content);
}