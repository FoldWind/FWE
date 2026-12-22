#include <stdio.h>
#include <stdlib.h>
char *get_main_page_content(char *wiki_name, char *wiki_language, char *path_template, char* path_main_page_absolute);
int character;
int main_page_content_length;
size_t position;
char *main_page_content;
FILE *main_page;