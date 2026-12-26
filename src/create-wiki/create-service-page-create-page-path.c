#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <locale.h>
char* create_service_page_create_page_path(char *wiki_name, char *wiki_language)
{
    int command_create_directory_length = 300;
    char exe_path[MAX_PATH];
    char root[MAX_PATH];
    char dir_path[MAX_PATH];
    static char path_service_page_create_page_absolute[MAX_PATH];
    char *command_create_directory = malloc(command_create_directory_length * sizeof(char));
    char suffix[10] = " вики";
    if (GetModuleFileNameA(NULL, exe_path, MAX_PATH) == 0)
    {
        fprintf(stderr, "create-main-page-path: cannot get exe path\n");
    }
    strcpy(root, exe_path);
    char *slash = strrchr(root, '\\');
    if (slash) *slash = '\0';
    slash = strrchr(root, '\\');
    if (slash) *slash = '\0';
    snprintf(dir_path, sizeof(dir_path), "%s\\host\\views\\wikies\\%s\\%s%s\\Служебная", root, wiki_language, wiki_name, suffix);
    snprintf(path_service_page_create_page_absolute, sizeof(path_service_page_create_page_absolute), "%s\\Создать страницу.html", dir_path, wiki_name, suffix);
    snprintf(command_create_directory, command_create_directory_length, "mkdir \"%s\"", dir_path);
    system(command_create_directory);
    free(command_create_directory);
    return path_service_page_create_page_absolute;
}