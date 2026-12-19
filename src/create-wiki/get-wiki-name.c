#include <string.h>
#include <stdio.h>
#include <stdlib.h>
char *get_wiki_name(int argc, char *argv[])
{
    int wiki_name_length = 35;
    char *wiki_name = malloc(wiki_name_length * sizeof(char));
    for(int counter = 0; counter < wiki_name_length; counter++)
    {
        wiki_name[counter] = argv[1][counter];
    }
    strncat(wiki_name, ".html", 5);
    return wiki_name;
}