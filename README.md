# Minishell

Repository Link: [here](https://github.com/kkur0z/minishell)
日本語版: [README.ja.md](README.ja.md)

Minishell is a small interactive shell written in C for the 42 curriculum. It implements a Bash-like prompt with command execution, environment handling, redirections, pipes, quoting, expansion, and the required built-in commands from the project subject.

## Features

- Interactive prompt using GNU Readline, with command history.
- External command execution through `PATH`, relative paths, and absolute paths.
- Built-ins: `echo -n`, `cd`, `pwd`, `export`, `unset`, `env`, and `exit`.
- Environment variable management and expansion, including `$?`.
- Quote handling for single quotes and double quotes.
- Redirections: `<`, `>`, `>>`, `<<`, and implemented stderr redirection with `2>`.
- Pipes with `|`.
- Command sequences with `;`.
- Signal behavior for `Ctrl-C`, `Ctrl-D`, and `Ctrl-\` in interactive mode.

## Prerequisites

- `cc`
- `make`
- GNU Readline development library
- Git submodule support

On macOS, the Makefile defaults to the system Readline compatibility layer. If you want to build against Homebrew Readline, install it first and use `READLINE=brew`.

On Linux, install the Readline development package, for example:

```sh
sudo apt-get install libreadline-dev
```

## Installation

Clone the repository and initialize its submodules:

```sh
git clone <repository-url>
cd minishell
git submodule update --init --recursive
```

Build the shell:

```sh
make
```

macOS with Homebrew Readline:

```sh
make READLINE=brew
```

If Homebrew installed Readline in a non-standard location, pass the prefix explicitly:

```sh
make READLINE=brew BREW_READLINE_PREFIX=/path/to/readline
```

## Usage

Start the shell:

```sh
./minishell
```

Example commands to try:

```sh
pwd
echo hello world
echo "$HOME"
echo $?
ls -la | grep minishell
cat < infile > outfile
cat << EOF
hello from heredoc
EOF
export NAME=minishell
env
cd ..
exit
```

## Development Workflow

Common Makefile targets:

```sh
make
make clean
make fclean
make re
```

Readline selection is controlled by the `READLINE` Makefile variable:

- `READLINE=apple`: macOS default.
- `READLINE=brew`: macOS with Homebrew Readline.
- `READLINE=linux`: Linux default.

## Testing and Checks

There is no committed automated test command in this repository. Useful local checks are:

```sh
make
norminette
```

For memory checks, use Valgrind on Linux. Readline may report its own reachable allocations; focus on leaks from this project code.

## Project Structure

```text
.
|-- Makefile
|-- main.c
|-- minishell.h
|-- defined.h
|-- command/    # built-ins and command execution
|-- env/        # environment list and export/env/unset helpers
|-- expand/     # variable expansion and quote removal
|-- parse/      # AST parser
|-- redirects/  # redirection and heredoc handling
|-- signal/     # interactive and child signal handling
|-- tokenize/   # lexer/tokenizer
`-- libft/      # required libft submodule
```

## Troubleshooting

If `make` fails with `libft.h` not found, initialize the submodule:

```sh
git submodule update --init --recursive
```

If Readline is not found on macOS, try the Homebrew configuration:

```sh
brew install readline
make READLINE=brew
```

If `make` still cannot locate Homebrew Readline, pass `BREW_READLINE_PREFIX` as shown in the installation section.
