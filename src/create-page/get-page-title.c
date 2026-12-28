#include <stdlib.h>
char *get_page_title(int argc, char *argv[])
{
    int page_title_length = 101;
    char *page_title = malloc(page_title_length * sizeof(char));
    for(int counter = 0; counter < page_title_length; counter++)
    {
        page_title[counter] = argv[3][counter];
    }
    return page_title;
}