#include "shell.h"

/**
 * find_path - finds the full path of a command
 * @cmd: command name
 *
 * Return: malloc'd full path, or NULL if not found
 */
char *find_path(char *cmd)
{
	char *path, *copy, *dir, *full;

	if (strchr(cmd, '/') != NULL)
	{
		if (access(cmd, X_OK) == 0)
			return (strdup(cmd));
		return (NULL);
	}
	path = get_env_value("PATH");
	if (path == NULL)
		return (NULL);
	copy = strdup(path);
	if (copy == NULL)
		return (NULL);
	dir = strtok(copy, ":");
	while (dir != NULL)
	{
		full = malloc(strlen(dir) + strlen(cmd) + 2);
		if (full == NULL)
			break;
		sprintf(full, "%s/%s", dir, cmd);
		if (access(full, X_OK) == 0)
		{
			free(copy);
			return (full);
		}
		free(full);
		dir = strtok(NULL, ":");
	}
	free(copy);
	return (NULL);
}
