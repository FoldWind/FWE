#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <locale.h>
char *get_main_page_template_path(char *wiki_name, char *wiki_language)
{
    char exe_path[MAX_PATH];
    char root[MAX_PATH];
    static char path_template[MAX_PATH];
    if (GetModuleFileNameA(NULL, exe_path, MAX_PATH) == 0)
    {
        fprintf(stderr, "create_wiki: cannot get exe path\n");
    }
    strcpy(root, exe_path);
    char *slash = strrchr(root, '\\');
    if (slash) *slash = '\0';
    slash = strrchr(root, '\\');
    if (slash) *slash = '\0';
    snprintf(path_template, sizeof(path_template), "%s\\src\\templates\\main-page-template.html", root);
    return path_template;
}