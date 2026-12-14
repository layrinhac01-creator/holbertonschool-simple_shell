# Simple Shell

A simple UNIX command interpreter written in C, as part of the Holberton School curriculum.
`hsh` reads commands from the standard input and executes them, like `/bin/sh`.

## Compilation

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

### Interactive mode

```
$ ./hsh
($) /bin/ls
hsh main.c shell.c
($) exit
$
```

### Non-interactive mode

```
$ echo "/bin/ls" | ./hsh
hsh main.c shell.c
$ cat test_ls_2 | ./hsh
hsh main.c shell.c test_ls_2
hsh main.c shell.c test_ls_2
```

## Features

- Displays a prompt and waits for the user to type a command
- Executes commands with their arguments
- Finds programs using the `PATH` environment variable
- Handles end of file (`Ctrl+D`)
- Built-in commands: `exit` and `env`
- Error messages in the same format as `sh`, using the program name (`argv[0]`)

## How it works

1. Display a prompt (interactive mode only)
2. Read a line with `getline`
3. Split the line into words with `strtok`
4. Find the program in the `PATH`
5. Create a child process with `fork`
6. Run the program with `execve` in the child
7. Wait for the child with `wait` in the parent
8. Repeat

## Manual

```
man ./man_1_simple_shell
```

## Authors

See the [AUTHORS](AUTHORS) file.
