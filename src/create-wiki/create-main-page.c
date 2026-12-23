#include <stdio.h>
#include <locale.h>
void create_main_page(char* path_main_page_absolute)
{
    FILE *main_page = fopen(path_main_page_absolute, "w");
    if (!main_page)
    {
        fprintf(stderr, "create_main_page: cannot create page %s\n", path_main_page_absolute);
    }
    fclose(main_page);
}