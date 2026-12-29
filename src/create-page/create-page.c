#include "get-wiki-language.h"
#include "get-wiki-name.h"
#include "get-page-title.h"
#include "create-page-path.h"
#include "create-page-fwt-path.h"
#include "create-page-function.h"
#include "free-variables.h"
int main(int argc, char *argv[])
{
    char *wiki_name = get_wiki_name(argc, argv);
    char *wiki_language = get_wiki_language(argc, argv);
    char *page_title = get_page_title(argc, argv);
    char *page_path = create_page_path(wiki_name, wiki_language, page_title);
    char *page_fwt_path = create_page_fwt_path(wiki_name, wiki_language, page_title);
    create_page_function(page_path);
    create_page_function(page_fwt_path);
    free_variables(wiki_name, wiki_language, page_title);
    return 0;
}