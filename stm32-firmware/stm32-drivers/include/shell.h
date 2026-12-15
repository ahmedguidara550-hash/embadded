#ifndef SHELL_H
#define SHELL_H

#include <stddef.h>
#define SHELL_MAX_ARGS 4U

/*split a text line into words, IN PLACE: spaces and tabs are replaced by '\0'
 *and argv[] points at the start of each word.Returns the number of words 
 *(at most max_args; extra words are ignored).this function only manipulates
 *text, so it can be tested on the PC.*/
size_t shell_tokenize(char *line,char *argv[],size_t max_args);

#endif /*SHELL_H*/