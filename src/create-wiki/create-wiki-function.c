#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../templates/main-page-template/get-main-page-template.h"
void create_wiki(int argc, char *argv[])
{
    int wiki_name_length = 35;
    char *wiki_name = malloc(wiki_name_length * sizeof(char));
    for(int counter = 0; counter < wiki_name_length; counter++)
    {
        wiki_name[counter] = argv[1][counter];
    }
    strncat(wiki_name, ".html", 5);
    size_t size = strlen(get_main_page_template());
    FILE * new_wiki = fopen(wiki_name, "w");
    char *main_page_template_content = get_main_page_template();
    if(new_wiki)
    {
        fwrite(main_page_template_content, 1, size, new_wiki);
        fclose(new_wiki);
    }
    free(wiki_name);
    free(main_page_template_content);
}