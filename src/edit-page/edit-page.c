#include "get-wiki-name.h"
#include "get-wiki-language.h"
#include "get-page-title.h"
#include "get-page-fwt-path.h"
#include "get-page-path.h"
int main(int argc, char *argv[])
{
    char *wiki_name = get_wiki_name(argc, argv);
    char *wiki_language = get_wiki_language(argc, argv);
    char *page_title = get_page_title(argc, argv);
    char *page_fwt_path = get_page_fwt_path(wiki_name, wiki_language, page_title);
    char *page_path = get_page_path(wiki_name, wiki_language, page_title);
    return 0;
}