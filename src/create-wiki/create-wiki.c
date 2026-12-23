#include <stdio.h>
#include <locale.h>
#include "get-wiki-name.h"
#include "get-wiki-language.h"
#include "get-main-page-template-path.h"
#include "get-env-path.h"
#include "get-main-page-content.h"
#include "create-main-page-path.h"
#include "create-env.h"
#include "create-main-page.h"
#include "set-wiki-language.h"

#include "free-variables.h"
int main(int argc, char *argv[])
{
    char *wiki_name = get_wiki_name(argc, argv);
    char *wiki_language = get_wiki_language(argc, argv);
    char *path_template = get_main_page_template_path(wiki_name, wiki_language);
    char *path_main_page_absolute = create_main_page_path(wiki_name, wiki_language);
    char *path_env_absolute = get_env_path(wiki_name, wiki_language);
    create_env(wiki_name, wiki_language, path_env_absolute);
    create_main_page(path_template, path_main_page_absolute);
    char *main_page_content = get_main_page_content(path_main_page_absolute);
    set_wiki_language(wiki_language, path_main_page_absolute, main_page_content);
    free_variables(wiki_name, wiki_language, path_template, path_main_page_absolute, path_env_absolute);
    return 0;
}