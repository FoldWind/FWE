#include <stdio.h>
#include <string.h>
#include <windows.h>
void create_env(char *wiki_name, char *wiki_language, char *path_env_absolute)
{
    FILE *env = fopen(path_env_absolute, "w");
    fputs(wiki_name, env);
    fputs("\n", env);
    fputs(wiki_language, env);
    if (!env)
    {
        fprintf(stderr, "create_env: cannot create env %s\n", path_env_absolute);
    }
    fclose(env);
}