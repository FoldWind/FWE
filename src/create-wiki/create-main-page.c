#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <locale.h>
void create_main_page(char *wiki_name, char *wiki_language)
{
    int main_page_template_content_length = 250;
    int path_main_page_length = 300;
    int command_create_directory_length = 300;
    char exe_path[MAX_PATH];
    char root[MAX_PATH];
    char dir_path[MAX_PATH];
    if (GetModuleFileNameA(NULL, exe_path, MAX_PATH) == 0)
    {
        fprintf(stderr, "create_wiki: cannot get exe path\n");
        return;
    }
    strcpy(root, exe_path);
    char *slash = strrchr(root, '\\');
    if (slash) *slash = '\0';
    slash = strrchr(root, '\\');
    if (slash) *slash = '\0';
    char path_template[MAX_PATH];
    snprintf(path_template, sizeof(path_template), "%s\\src\\templates\\main-page-template.html", root);
    char *main_page_template_content = malloc(main_page_template_content_length * sizeof(char));
    char *path_main_page = malloc(path_main_page_length * sizeof(char));
    const char *pre_path_main_page = "..\\..\\wikies\\views\\";
    for(int counter = 0; counter < strlen(pre_path_main_page); counter++)
    {
        path_main_page[counter] = pre_path_main_page[counter];
    }
    for(int counter = strlen(pre_path_main_page); counter < strlen(pre_path_main_page) + strlen(wiki_language); counter++)
    {
        path_main_page[counter] = wiki_language[counter - strlen(pre_path_main_page)];
    }
    int prefix_length = strlen(pre_path_main_page);
    int language_length = strlen(wiki_language);
    int name_length = strlen(wiki_name);
    path_main_page[prefix_length + language_length] = '\\';
    for(int counter = 0; counter < name_length; counter++)
    {
        path_main_page[prefix_length + language_length + 1 + counter] = wiki_name[counter];
    }
    path_main_page[prefix_length + language_length + 1 + name_length] = '\0';
    char path_main_page_absolute[MAX_PATH];
    snprintf(dir_path, sizeof(dir_path), "%s\\wikies\\views\\%s\\%s", root, wiki_language, wiki_name);
    snprintf(path_main_page_absolute, sizeof(path_main_page_absolute), "%s\\%s.csp", dir_path, wiki_name);
    char *command_create_directory = malloc(command_create_directory_length * sizeof(char));
    const char *command_pre = "mkdir \"";
    int command_pre_length = strlen(command_pre);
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
    snprintf(dir_path, sizeof(dir_path), "%s\\wikies\\views\\%s\\%s", root, wiki_language, wiki_name);
    FILE * main_page_template = fopen(path_template, "r");
    if (!main_page_template)
    {
        fprintf(stderr, "create_wiki: cannot open template %s\n", path_template);
        free(main_page_template_content);
        free(path_main_page);
        return;
    }
    FILE * main_page = fopen(path_main_page_absolute, "w");
    if (!main_page)
    {
        fprintf(stderr, "create_wiki: cannot create page %s\n", path_main_page_absolute);
        fclose(main_page_template);
        free(main_page_template_content);
        free(path_main_page);
        return;
    }
    while((fgets(main_page_template_content, main_page_template_content_length, main_page_template)) != NULL)
    {
        fputs(main_page_template_content, main_page);
    }
    fclose(main_page_template);
    fclose(main_page);
    free(command_create_directory);
    free(main_page_template_content);
    free(wiki_name);
    free(path_main_page);
}