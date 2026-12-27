#include "minishell.h"
#include <assert.h>
#include <string.h>

t_var g_var;

static void clean(void)
{
    free_env_lst();
    free_paths();
    free_envp();
}

int main(void)
{
    char path[] = "PATH=/usr/bin::/bin:";
    char value[] = "TOKEN=a=b";
    char empty[] = "EMPTY=";
    char *sample[] = {path, value, empty, NULL};
    char *missing[] = {"TOKEN=x", NULL};
    char *empty_path[] = {"PATH=", NULL};
    char **words;

    assert(prepare_env_lst(sample) == 0);
    path[5] = 'X';
    value[6] = 'X';
    assert(strcmp(get_env_value("PATH"), "/usr/bin::/bin:") == 0);
    assert(strcmp(get_env_value("TOKEN"), "a=b") == 0);
    assert(strcmp(get_env_value("EMPTY"), "") == 0);
    puts("PASS: owned strings; embedded equals and empty values");

    assert(get_paths() == 0);
    assert(strcmp(g_var.paths[0], "/usr/bin/") == 0);
    assert(strcmp(g_var.paths[1], "./") == 0);
    assert(strcmp(g_var.paths[2], "/bin/") == 0);
    assert(strcmp(g_var.paths[3], "./") == 0 && !g_var.paths[4]);
    puts("PASS: PATH parsing preserves empty components");

    assert(recreate_envp() == 0);
    assert(strcmp(g_var.envp[1], "TOKEN=a=b") == 0);
    assert(strcmp(g_var.envp[2], "EMPTY=") == 0 && !g_var.envp[3]);
    assert(set_env_value("TOKEN", "changed") == 0);
    assert(recreate_envp() == 0);
    assert(strcmp(g_var.envp[1], "TOKEN=changed") == 0);
    puts("PASS: null-terminated environment snapshot can be rebuilt");

    assert(prepare_env_lst(missing) == 0 && get_paths() == 0);
    assert(g_var.paths && !g_var.paths[0]);
    assert(prepare_env_lst(empty_path) == 0 && get_paths() == 0);
    assert(strcmp(g_var.paths[0], "./") == 0 && !g_var.paths[1]);
    assert(prepare_env_lst(NULL) == 0 && recreate_envp() == 0);
    assert(g_var.envp && !g_var.envp[0]);
    puts("PASS: missing/empty PATH and zero environment entries");

    words = parse_words("echo 'a b' \"c d\" \"\" x\\ y");
    assert(words && strcmp(words[1], "a b") == 0);
    assert(strcmp(words[2], "c d") == 0 && strcmp(words[3], "") == 0);
    assert(strcmp(words[4], "x y") == 0 && !words[5]);
    ft_matrixfree(words);
    assert(parse_words("echo 'unfinished") == NULL);
    assert(parse_words("echo a | cat") == NULL);
    puts("PASS: quoting/empty arguments; reject unsupported syntax");

    clean();
    clean();
    assert(!g_var.env_lst && !g_var.paths && !g_var.envp);
    puts("PASS: idempotent cleanup");
    puts("All 6 environment/parser regression tests passed.");
    return (0);
}
