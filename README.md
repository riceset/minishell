<h1 align="center">minishell</h1>

<p align="center"><b><i>A small Unix command interpreter in C, built as a 42 learning project.</i></b></p>

## Interactive session

![Captured minishell interactive session](docs/assets/minishell-session.png)

*Actual pseudoterminal session on Apple Silicon macOS, rendered as a PNG. The process was started with an isolated example environment.*

## Build

Requires a C compiler, Make and GNU Readline. On macOS:

```sh
brew install readline
```

On Debian or Ubuntu, install `build-essential` and `libreadline-dev`.

```sh
git clone https://github.com/riceset/minishell.git
cd minishell
make
./minishell
```

The Makefile builds the bundled libft and locates Homebrew Readline automatically on macOS.

## What works

- Interactive prompt and Readline history, with non-interactive input and clean EOF handling.
- Simple external commands through PATH or an explicit executable path.
- Single and double quotes, escaped characters and empty quoted arguments.
- Basic `cd`, `env` and `exit` builtins and child exit status propagation.
- Environment variables stored in an owned circular doubly linked list.

This remains a **partial shell implementation**, not a Bash-compatible or complete 42 submission. Pipelines, redirects, expansions, export/unset, compound commands and full interactive signal handling are not implemented. Unsupported operators are rejected rather than silently interpreted.

## Corrections

| Original problem | Correction |
| --- | --- |
| Environment nodes pointed into freed temporary strings | Nodes duplicate and own their keys and values; cleanup frees each allocation exactly once. |
| Splitting on every equals sign lost parts of values | Split at the first equals sign, preserving empty values and remaining equals signs. |
| PATH assumed to exist and contain non-empty components | Handle missing PATH, preserve empty components as the current directory and rebuild safely. |
| Environment arrays were not safely recreated | Allocate a null-terminated `envp` snapshot without consuming the list; release old snapshots only after success. |
| Bundled `ft_strjoin` unexpectedly freed its first argument | Make concatenation non-owning, with the caller responsible for its input strings. |
| Interactive loop was commented out; Readline failed to build on macOS | Restore the command loop, EOF cleanup and minimal command execution; include stdio before Readline and locate its headers/library. |

### Regression example

From [tests/test_env.c](tests/test_env.c), this verifies that the parsed environment owns its strings and retains embedded equals signs:

```c
char path[] = "PATH=/usr/bin::/bin:";
char value[] = "TOKEN=a=b";
char empty[] = "EMPTY=";
char *sample[] = {path, value, empty, NULL};

assert(prepare_env_lst(sample) == 0);
path[5] = 'X';
value[6] = 'X';
assert(strcmp(get_env_value("TOKEN"), "a=b") == 0);
assert(strcmp(get_env_value("EMPTY"), "") == 0);
```

## Tests

```sh
make test
```

![Actual environment, parser and shell regression output](docs/assets/minishell-tests.png)

*Actual regression output; the two invalid-input diagnostics come from intentional negative tests.*

Six environment/parser cases and three shell scenario groups passed on Apple Silicon macOS, including an AddressSanitizer and UndefinedBehaviorSanitizer build (leak detection disabled for that run). A separate pseudoterminal session verified the interactive prompt, quoted input, environment output, directory changes and exit.

## Source layout

| Path | Role |
| --- | --- |
| `sources/environment/` | Environment and PATH management |
| `sources/linked_list/` | Circular doubly linked list |
| `sources/commands/` | Argument parser and command execution |
| `sources/line_handling/` | Readline integration |
| `tests/` | Regression tests |

Built with a teammate as a learning exercise at 42. See the [contributors](https://github.com/riceset/minishell/graphs/contributors).
