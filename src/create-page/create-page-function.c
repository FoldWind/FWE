#include <stdio.h>
void create_page_function(char* path_page)
{
    FILE *page = fopen(path_page, "w");
    if (!page)
    {
        fprintf(stderr, "create_page_function: cannot create page %s\n", path_page);
    }
    fclose(page);
}