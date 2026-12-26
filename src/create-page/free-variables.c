#include <stdlib.h>
void free_variables(char *wiki_name, char *wiki_language, char *page_title)
{
    free(wiki_name);
    free(wiki_language);
    free(page_title);
}