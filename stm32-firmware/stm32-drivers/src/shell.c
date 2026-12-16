#include "shell.h"
 
size_t shell_tokenize(char *line, char *argv[], size_t max_args)
{
    size_t argc = 0U;
 
    if ((line == NULL) || (argv == NULL))
    {
        return 0U;
    }
 
    char *p = line;
    while ((*p != '\0') && (argc < max_args))
    {
        while ((*p == ' ') || (*p == '\t'))      /* skip separators */
        {
            *p = '\0';
            p++;
        }
        if (*p == '\0')
        {
            break;
        }
        argv[argc] = p;                          /* a word starts here */
        argc++;
        while ((*p != '\0') && (*p != ' ') && (*p != '\t'))
        {
            p++;                                 /* walk to the end of the word */
        }
        if (*p != '\0')
        {
            *p = '\0';                           /* end the word, also the last one we keep */
            p++;
        }
    }
    return argc;
}
