#include <stdio.h>
#include "create-main-page.h"
#include "get-wiki-name.h"
int main(int argc, char *argv[])
{
    char *wiki_name = get_wiki_name(argc, argv);
    create_main_page(argc, argv, wiki_name);
    return 0;
}