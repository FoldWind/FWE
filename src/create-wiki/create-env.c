#include <stdio.h>
#include <string.h>
#include <windows.h>
void create_env(const char *wiki_name, const char *wiki_language)
{
    char exe_path[MAX_PATH];
    char root[MAX_PATH];
    char dir_path[MAX_PATH];
    char path_env_absolute[MAX_PATH];
    if (!GetModuleFileNameA(NULL, exe_path, MAX_PATH))
    {
        fprintf(stderr, "create_env: GetModuleFileNameA failed\n");
        return;
    }
    strcpy(root, exe_path);
    char *slash = strrchr(root, '\\');
    if (!slash)
    {
        fprintf(stderr, "create_env: bad exe path\n"); return;
    }
    *slash = '\0';
    slash = strrchr(root, '\\');
    if (!slash)
    {
        fprintf(stderr, "create_env: bad exe path\n"); return;
    }
    *slash = '\0';
    snprintf(dir_path, sizeof(dir_path), "%s\\wikies\\views\\%s\\%s", root, wiki_language, wiki_name);
    snprintf(path_env_absolute, sizeof(path_env_absolute), "%s\\.env", dir_path);
    FILE *env = fopen(path_env_absolute, "w");
    fputs(wiki_name, env);
    fputs("\n", env);
    fputs(wiki_language, env);
    if (!env)
    {
        fprintf(stderr, "create_env: cannot create env %s\n", path_env_absolute);
        return;
    }
    fclose(env);
}