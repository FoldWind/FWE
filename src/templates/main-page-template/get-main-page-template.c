#include <stdio.h>
#include <stdlib.h>
char *get_main_page_template(void)
{
    int main_page_template_length = 223;
    char *main_page_template_content = malloc(main_page_template_length * sizeof(char));
    FILE *main_page = fopen("main_page_template.html", "rb");
    if(main_page)
    {
        for(int counter = 0; counter < main_page_template_length; counter++)
        {
            putc(main_page_template_content[counter], main_page);
        }
        fclose(main_page);
    }
    return main_page_template_content;
}