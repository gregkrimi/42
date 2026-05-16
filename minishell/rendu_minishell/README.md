*This project has been created as part of the 42 curriculum by gpelmard and Nico.*

# Minishell

## Description

Minishell is a small Unix shell written in C.

The goal of the project is to reproduce the core behavior of a command-line
interpreter: displaying a prompt, reading user input, parsing commands, handling
redirections and pipes, expanding environment variables, executing programs, and
implementing a set of required built-in commands.

This project is mainly about understanding processes, file descriptors, signals,
environment variables, parsing, and command execution.

The shell follows the mandatory part of the 42 subject and takes Bash as a
reference when a behavior is unclear.

## Instructions

### Requirements

This project requires:

- `cc`
- `make`
- the `readline` library

On Debian/Ubuntu-based systems, `readline` can be installed with:

```sh
sudo apt install libreadline-dev
```

### Compilation

Compile the project with:

```sh
make
```

The executable is named:

```sh
./minishell
```

### Execution

Run the shell with:

```sh
./minishell
```

You should then see the interactive prompt:

```sh
minishell$
```

### Cleaning

Remove object files:

```sh
make clean
```

Remove object files, the executable, and the compiled libft:

```sh
make fclean
```

Rebuild everything from scratch:

```sh
make re
```

## Mandatory Features

The shell implements the following mandatory features:

- an interactive prompt
- command history with `readline`
- executable search using the `PATH` environment variable
- execution through relative or absolute paths
- single quotes, which prevent interpretation of metacharacters
- double quotes, which prevent interpretation except for `$`
- environment variable expansion with `$VAR`
- exit status expansion with `$?`
- input redirection with `<`
- output redirection with `>`
- append output redirection with `>>`
- heredoc input with `<<`
- pipes with `|`
- signal behavior for `ctrl-C`, `ctrl-D`, and `ctrl-\`
- at most one global variable, used only to store the received signal number

The required built-ins are:

- `echo` with the `-n` option
- `cd` with a relative or absolute path
- `pwd` without options
- `export` without options
- `unset` without options
- `env` without options or arguments
- `exit` without options

## Project Structure

```text
includes/
  minishell.h

src/
  main.c
  lexer/
  parser/
  expander/
  executor/
  builtins/
  signals/
  free/
  utils/
  libft/
```

Main responsibilities:

- `lexer`: splits the input line into tokens
- `parser`: builds command structures from tokens
- `expander`: handles quotes, `$VAR`, and `$?`
- `executor`: runs commands, pipes, redirections, and heredocs
- `builtins`: implements the required shell built-ins
- `signals`: handles interactive and child-process signal behavior
- `free`: releases allocated project structures
- `libft`: contains helper functions allowed by the subject

## Usage Examples

```sh
minishell$ echo hello
hello
```

```sh
minishell$ echo "$USER"
gpelmard
```

```sh
minishell$ echo hello > file.txt
```

```sh
minishell$ cat < file.txt | wc -l
```

```sh
minishell$ cat << EOF
hello
EOF
```

## Scope Limits

The following features are not part of the mandatory subject and are not required
for this implementation:

- `&&`
- `||`
- parentheses for command priority
- wildcard expansion with `*`
- semicolon command separator
- backslash escaping

## Resources

Classic references used for this project:

- Bash manual: https://www.gnu.org/software/bash/manual/
- GNU Readline documentation: https://tiswww.case.edu/php/chet/readline/readline.html
- Linux manual pages: https://man7.org/linux/man-pages/
- `fork`, `execve`, `pipe`, `dup2`, `waitpid`, `signal`, and `sigaction` man pages
- 42 Minishell subject, version 10.0
- Chat Gpt

AI was used as an assistance tool for:

- drafting and improving this README
- identifying Norminette error categories
- helping reorganize source files by theme
- proposing small refactors while preserving the original logic

