#include <stdlib.h>
#include <locale.h>
void free_variables(char *wiki_name, char *wiki_language, char *path_template, char *path_main_page_absolute, char *path_env_absolute)
{
    free(wiki_name);
    free(wiki_language);
    free(path_template);
    free(path_main_page_absolute);
    free(path_env_absolute);
}