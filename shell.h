#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

extern char **environ;

#define PROMPT "($) "
#define DELIM " \t\r\n"

/* utils.c */
char **split_line(char *line);
char *get_env_value(const char *name);
void print_env(void);

/* path.c */
char *find_path(char *cmd);

/* exec.c */
int execute(char **args, char *prog, int count);

#endif /* SHELL_H */
