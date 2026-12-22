#include <stdio.h>
#include <string.h>
#include <windows.h>
char *get_env_path(char *wiki_name, char *wiki_language)
{
    char exe_path[MAX_PATH];
    char root[MAX_PATH];
    char dir_path[MAX_PATH];
    static char path_env_absolute[MAX_PATH];
    if (!GetModuleFileNameA(NULL, exe_path, MAX_PATH))
    {
        fprintf(stderr, "create_env: GetModuleFileNameA failed\n");
    }
    strcpy(root, exe_path);
    char *slash = strrchr(root, '\\');
    if (!slash)
    {
        fprintf(stderr, "create_env: bad exe path\n");
    }
    *slash = '\0';
    slash = strrchr(root, '\\');
    if (!slash)
    {
        fprintf(stderr, "create_env: bad exe path\n");
    }
    *slash = '\0';
    snprintf(dir_path, sizeof(dir_path), "%s\\wikies\\views\\%s\\%s", root, wiki_language, wiki_name);
    snprintf(path_env_absolute, sizeof(path_env_absolute), "%s\\.env", dir_path);
    return path_env_absolute;
}