#include "shell.h"

/**
 * split_line - splits a line into tokens
 * @line: the line to split (modified by strtok)
 *
 * Return: NULL-terminated array of tokens, or NULL on failure
 */
char **split_line(char *line)
{
	char **args;
	char *tok;
	size_t i = 0;

	args = malloc(sizeof(char *) * (strlen(line) / 2 + 2));
	if (args == NULL)
		return (NULL);
	tok = strtok(line, DELIM);
	while (tok != NULL)
	{
		args[i++] = tok;
		tok = strtok(NULL, DELIM);
	}
	args[i] = NULL;
	return (args);
}

/**
 * get_env_value - gets the value of an environment variable
 * @name: variable name
 *
 * Return: pointer to the value, or NULL if not found
 */
char *get_env_value(const char *name)
{
	size_t len = strlen(name);
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			return (environ[i] + len + 1);
	}
	return (NULL);
}

/**
 * print_env - prints the current environment
 */
void print_env(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		write(STDOUT_FILENO, environ[i], strlen(environ[i]));
		write(STDOUT_FILENO, "\n", 1);
	}
}
