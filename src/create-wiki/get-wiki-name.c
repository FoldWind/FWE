#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
char *get_wiki_name(int argc, char *argv[])
{
    int wiki_name_length = 36;
    char *wiki_name = malloc(wiki_name_length * sizeof(char));
    for(int counter = 0; counter < wiki_name_length; counter++)
    {
        wiki_name[counter] = argv[1][counter];
    }
    return wiki_name;
}