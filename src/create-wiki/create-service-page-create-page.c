#include <stdio.h>
#include <locale.h>
void create_service_page_create_page(char* path_service_page_create_page_absolute)
{
    FILE *service_page_create_page = fopen(path_service_page_create_page_absolute, "w");
    if (!service_page_create_page)
    {
        fprintf(stderr, "create_service_page_create_page: cannot create page %s\n", path_service_page_create_page_absolute);
    }
    fclose(service_page_create_page);
}