<h1 align="center">minishell</h1>

<p align="center"><b><i>An early Unix shell implementation in C, built for the 42 curriculum.</i></b></p>

<p align="center"><img src="docs/assets/minishell-session.png" alt="Real minishell PTY session with quoted input, env and cd" width="760"></p>

*Actual interactive session after the environment and prompt fixes in [PR #1](https://github.com/riceset/minishell/pull/1). The main branch still contains the historical implementation.*


> [!NOTE]
> This repository is an incomplete historical implementation, not a Bash-compatible production shell. The interactive loop in `sources/main.c` is commented out. The environment preparation routine also has a lifetime bug: it stores pointers from a split string, then frees the split array and its strings.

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

### macOS build note

With Homebrew Readline installed, the historical Makefile can be built by supplying the include and library paths and pre-including `stdio.h`:

```sh
make -C libraries/libft
make CFLAGS="-Wall -Wextra -Werror -include stdio.h -I includes -I libraries/libft/includes -I $(brew --prefix readline)/include" \
  LIBS_PATH="-L./libraries/libft -L$(brew --prefix readline)/lib"
```

## Demonstration: environment and PATH

The following standalone harness exercises the repository's actual circular-list and PATH functions with sample values. It constructs the list directly to avoid the lifetime bug in `prepare_env_lst`; it is not an interactive shell transcript.

```c
#include <stdio.h>
#include "minishell.h"

t_var g_var;

int main(void)
{
    g_var.env_lst = env_cdll_lstinit();
    env_cdll_lstadd_back(&g_var.env_lst,
        env_cdll_lstnew("PATH", "/usr/bin:/bin"));
    env_cdll_lstadd_back(&g_var.env_lst,
        env_cdll_lstnew("DEMO", "hello"));
    print_env_lst();
    puts("Search directories:");
    get_paths();
    print_paths();
    free_paths();
    free_env_lst();
    return 0;
}
```

Save as `demo.c`, build the bundled libft, then compile (run with macOS Homebrew Readline headers installed):

```sh
make -C libraries/libft
cc -include stdio.h -Wall -Wextra -Werror -I includes \
  -I libraries/libft/includes -I "$(brew --prefix readline)/include" demo.c \
  sources/environment/get_paths.c sources/environment/print_paths.c \
  sources/environment/print_env_lst.c sources/environment/free_paths.c \
  sources/environment/free_env_lst.c sources/linked_list/*.c \
  libraries/libft/libft.a -o demo
./demo
```

Actual output:

```text
PATH=/usr/bin:/bin
DEMO=hello
Search directories:
/usr/bin/
/bin/
```

## Fix verification (open PR)

![Actual regression test output](docs/assets/minishell-tests.png)

[View the fixes and regression tests](https://github.com/riceset/minishell/pull/1).

## Source layout

| Path | Role |
| --- | --- |
| `sources/environment/` | Environment and PATH preparation |
| `sources/linked_list/` | Environment list operations |
| `sources/line_handling/` | Readline integration |
| `includes/` | Types and declarations |

Built with a teammate as a learning exercise at 42. See the [contributors](https://github.com/riceset/minishell/graphs/contributors).
