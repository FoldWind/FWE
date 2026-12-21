#include <stdio.h>
#include <locale.h>
#include "create-main-page.h"
#include "create-env.h"
#include "get-wiki-name.h"
#include "get-wiki-language.h"
int main(int argc, char *argv[])
{
    char *wiki_language = get_wiki_language(argc, argv);
    char *wiki_name = get_wiki_name(argc, argv);
    create_main_page(wiki_name, wiki_language);
    create_env(wiki_name, wiki_language);
    return 0;
}