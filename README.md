<h1 align="center">minishell</h1>

<p align="center"><b><i>An early Unix shell implementation in C, built for the 42 curriculum.</i></b></p>

> [!NOTE]
> This repository is an incomplete historical implementation, not a Bash-compatible production shell. The interactive loop in `sources/main.c` is commented out.

## What it explores

- Reading and maintaining environment variables in a circular doubly linked list.
- Parsing the executable search paths from the process environment.
- Using GNU Readline to capture commands and maintain command history.
- Creating and freeing the associated data structures.

## Build

The Makefile links against the bundled `libft` and Readline. Install a C compiler, Make, and the appropriate Readline development library for your platform.

```sh
git clone https://github.com/riceset/minishell.git
cd minishell
make
```

## Source layout

| Path | Role |
| --- | --- |
| `sources/environment/` | Environment and PATH preparation |
| `sources/linked_list/` | Environment list operations |
| `sources/line_handling/` | Readline integration |
| `includes/` | Types and declarations |

Built with a teammate as a learning exercise at 42. See the [contributors](https://github.com/riceset/minishell/graphs/contributors).
