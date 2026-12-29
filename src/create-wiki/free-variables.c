#include <stdlib.h>
void free_variables(char *wiki_name, char *wiki_language, char *path_main_page)
{
    free(wiki_name);
    free(wiki_language);
    free(path_main_page);
}