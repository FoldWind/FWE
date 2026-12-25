#include <stdio.h>
#include <locale.h>
#include "get-wiki-name.h"
#include "get-wiki-language.h"
#include "create-main-page-path.h"
#include "create-main-page.h"
#include "free-variables.h"
int main(int argc, char *argv[])
{
    char *wiki_name = get_wiki_name(argc, argv);
    char *wiki_language = get_wiki_language(argc, argv);
    char *path_main_page_absolute = create_main_page_path(wiki_name, wiki_language);
    create_main_page(path_main_page_absolute);
    free_variables(wiki_name, wiki_language, path_main_page_absolute);
    return 0;
}