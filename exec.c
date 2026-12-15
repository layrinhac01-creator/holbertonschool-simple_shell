#include "shell.h"

/**
 * execute - runs a command in a child process
 * @args: NULL-terminated argument array
 * @prog: name of the shell (argv[0]) for error messages
 * @count: current line number
 *
 * Return: exit status of the command
 */
int execute(char **args, char *prog, int count)
{
	char *cmd;
	pid_t pid;
	int status;

	cmd = find_path(args[0]);
	if (cmd == NULL)
	{
		fprintf(stderr, "%s: %d: %s: not found\n", prog, count, args[0]);
		return (127);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(prog);
		free(cmd);
		return (1);
	}
	if (pid == 0)
	{
		execve(cmd, args, environ);
		perror(prog);
		_exit(126);
	}
	waitpid(pid, &status, 0);
	free(cmd);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}
