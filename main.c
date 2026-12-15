#include "shell.h"

/**
 * main - simple shell entry point
 * @ac: argument count
 * @av: argument vector
 *
 * Return: exit status of the last command
 */
int main(int ac, char **av)
{
	char *line = NULL;
	size_t size = 0;
	char **args;
	int status = 0, count = 0;

	(void)ac;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, PROMPT, 4);
		if (getline(&line, &size, stdin) == -1)
		{
			if (isatty(STDIN_FILENO))
				write(STDOUT_FILENO, "\n", 1);
			break;
		}
		count++;
		args = split_line(line);
		if (args == NULL || args[0] == NULL)
		{
			free(args);
			continue;
		}
		if (strcmp(args[0], "exit") == 0)
		{
			free(args);
			free(line);
			exit(status);
		}
		if (strcmp(args[0], "env") == 0)
			print_env();
		else
			status = execute(args, av[0], count);
		free(args);
	}
	free(line);
	return (status);
}
