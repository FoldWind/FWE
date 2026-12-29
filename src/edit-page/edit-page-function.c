#include <stdio.h>
#include "edit-page-paragraphs.h"
void edit_page_function(char *page_fwt_path, char * page_path)
{
    FILE *page_fwt = fopen(page_fwt_path, "r");
    if (!page_fwt)
    {
        fprintf(stderr, "edit-page-function: cannot open fwt-page %s\n", page_fwt_path);
    }
    FILE *page = fopen(page_path, "w");
    if (!page)
    {
        fprintf(stderr, "edit-page-function: cannot open page %s\n", page_path);
    }
    fclose(page_fwt);
    fclose(page);
}