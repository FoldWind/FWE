#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <locale.h>
char* create_main_page_path(char *wiki_name, char *wiki_language)
{
    const char *pre_path_main_page = "..\\..\\host\\views\\wikies\\";
    const char *command_pre = "mkdir \"";
    int path_main_page_length = 300;
    int command_create_directory_length = 300;
    int prefix_length = strlen(pre_path_main_page);
    int language_length = strlen(wiki_language);
    int name_length = strlen(wiki_name);
    int command_pre_length = strlen(command_pre);
    char exe_path[MAX_PATH];
    char root[MAX_PATH];
    char dir_path[MAX_PATH];
    static char path_main_page_absolute[MAX_PATH];
    char *path_main_page = malloc(path_main_page_length * sizeof(char));
    char *command_create_directory = malloc(command_create_directory_length * sizeof(char));
    char suffix[10] = " вики";
    if (GetModuleFileNameA(NULL, exe_path, MAX_PATH) == 0)
    {
        fprintf(stderr, "create_wiki: cannot get exe path\n");
    }
    strcpy(root, exe_path);
    char *slash = strrchr(root, '\\');
    if (slash) *slash = '\0';
    slash = strrchr(root, '\\');
    if (slash) *slash = '\0';
    for(int counter = 0; counter < strlen(pre_path_main_page); counter++)
    {
        path_main_page[counter] = pre_path_main_page[counter];
    }
    for(int counter = strlen(pre_path_main_page); counter < strlen(pre_path_main_page) + strlen(wiki_language); counter++)
    {
        path_main_page[counter] = wiki_language[counter - strlen(pre_path_main_page)];
    }
    path_main_page[prefix_length + language_length] = '\\';
    for(int counter = 0; counter < name_length; counter++)
    {
        path_main_page[prefix_length + language_length + 1 + counter] = wiki_name[counter];
    }
    path_main_page[prefix_length + language_length + 1 + name_length] = '\0';
    snprintf(dir_path, sizeof(dir_path), "%s\\host\\views\\wikies\\%s\\%s%s", root, wiki_language, wiki_name, suffix);
    snprintf(path_main_page_absolute, sizeof(path_main_page_absolute), "%s\\%s%s.html", dir_path, wiki_name, suffix);
    for(int counter = 0; counter < command_pre_length; counter++)
    {
        command_create_directory[counter] = command_pre[counter];
    }
    for(int counter = 0; dir_path[counter] != '\0' && counter < command_create_directory_length - 2; counter++)
    {
        command_create_directory[command_pre_length + counter] = dir_path[counter];
    }
    command_create_directory[command_pre_length + strlen(dir_path)] = '"';
    command_create_directory[command_pre_length + strlen(dir_path) + 1] = '\0';
    system(command_create_directory);
    free(command_create_directory);
    free(path_main_page);
    return path_main_page_absolute;
}