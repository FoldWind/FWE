#include "get-wiki-name.h"
#include "get-wiki-language.h"
#include "get-page-title.h"
int main(int argc, char *argv[])
{
    char *wiki_name = get_wiki_name(argc, argv);
    char *wiki_language = get_wiki_language(argc, argv);
    char *page_title = get_page_title(argc, argv);
    return 0;
}