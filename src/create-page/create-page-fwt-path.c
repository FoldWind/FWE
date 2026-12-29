#include <stdio.h>
#include <string.h>
#include <windows.h>
char* create_page_fwt_path(char *wiki_name, char *wiki_language, char* page_title)
{
    char exe_path[MAX_PATH];
    char root[MAX_PATH];
    char dir_path[MAX_PATH];
    static char path_page_absolute[MAX_PATH];
    if (GetModuleFileNameA(NULL, exe_path, MAX_PATH) == 0)
    {
        fprintf(stderr, "create-page-fwt-path: cannot get exe path\n");
    }
    strcpy(root, exe_path);
    char *slash = strrchr(root, '\\');
    if (slash) *slash = '\0';
    slash = strrchr(root, '\\');
    if (slash) *slash = '\0';
    snprintf(dir_path, sizeof(dir_path), "%s\\host\\views\\wikies\\%s\\%s", root, wiki_language, wiki_name);
    snprintf(path_page_absolute, sizeof(path_page_absolute), "%s\\%s.fwt", dir_path, page_title);
    return path_page_absolute;
}