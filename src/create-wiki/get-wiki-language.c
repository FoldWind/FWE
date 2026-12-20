#include <stdio.h>
#include <stdlib.h>
char *get_wiki_language(int argc, char *argv[])
{
    int wiki_language_length = 256;
    char *wiki_language = malloc(wiki_language_length * sizeof(char));
    for(int counter = 0; counter < wiki_language_length; counter++)
    {
        wiki_language[counter] = argv[2][counter];
    }
    return wiki_language;
}