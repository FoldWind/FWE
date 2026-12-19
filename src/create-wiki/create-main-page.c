#include <stdio.h>
#include <stdlib.h>
void create_main_page(char *wiki_name)
{
    int main_page_template_length = 250;
    char *main_page_template_content = malloc(main_page_template_length * sizeof(char));
    const char *path = "../src/templates/main-page-template.html";
    FILE * main_page_template = fopen(path, "r");
    FILE * main_page = fopen(wiki_name, "w");
    if(main_page_template && main_page)
    {
        while((fgets(main_page_template_content, main_page_template_length, main_page_template)) != NULL)
        {
            fputs(main_page_template_content, main_page);
        }
    }
    fclose(main_page_template);
    fclose(main_page);
    free(main_page_template_content);
    free(wiki_name);
}