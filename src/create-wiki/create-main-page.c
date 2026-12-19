#include <stdio.h>
#include <stdlib.h>
void create_main_page(int argc, char *argv[], char *wiki_name)
{
    int main_page_template_length = 223;
    char *main_page_template_content = malloc(main_page_template_length * sizeof(char));
    char path[55] = "../templates/main-page-template/main-page-template.html";
    FILE * main_page_template = fopen(path, "r");
    FILE * main_page = fopen(wiki_name, "w");
    while((fgets(main_page_template_content, main_page_template_length, main_page_template)) != NULL)
    {
        fputs(main_page_template_content, main_page);
    }
    fclose(main_page_template);
    fclose(main_page);
    free(main_page_template_content);
    free(wiki_name);
}