#include "minishell.h"
#include <errno.h>

static int exit_command(char **args, int *should_exit, int last_status)
{
    long value;
    char *end;

    if (!args[1])
        return (*should_exit = 1, last_status);
    errno = 0;
    value = strtol(args[1], &end, 10);
    if (errno || !*args[1] || *end)
    {
        fprintf(stderr, "minishell: exit: numeric argument required\n");
        return (*should_exit = 1, 2);
    }
    if (args[2])
    {
        fprintf(stderr, "minishell: exit: too many arguments\n");
        return (1);
    }
    *should_exit = 1;
    return ((unsigned char)value);
}

static int cd_command(char **args)
{
    const char *path = args[1];
    char *old_dir;
    char *new_dir;
    int failed = 0;

    if (args[1] && args[2])
        return (fprintf(stderr, "minishell: cd: too many arguments\n"), 1);
    if (!path)
        path = get_env_value("HOME");
    if (!path)
        return (fprintf(stderr, "minishell: cd: HOME not set\n"), 1);
    old_dir = getcwd(NULL, 0);
    if (chdir(path) < 0)
        return (perror("minishell: cd"), free(old_dir), 1);
    new_dir = getcwd(NULL, 0);
    if (old_dir)
        failed |= set_env_value("OLDPWD", old_dir);
    if (new_dir)
        failed |= set_env_value("PWD", new_dir);
    free(old_dir);
    free(new_dir);
    return (failed);
}

static int try_exec(char **args)
{
    size_t i = 0;
    int failure = 127;
    char *path;

    if (ft_strchr(args[0], '/'))
    {
        execve(args[0], args, g_var.envp);
        failure = (errno == ENOENT || errno == ENOTDIR) ? 127 : 126;
        perror(args[0]);
        return (failure);
    }
    while (g_var.paths && g_var.paths[i])
    {
        path = ft_strjoin(g_var.paths[i++], args[0]);
        if (!path)
            return (126);
        execve(path, args, g_var.envp);
        if (errno != ENOENT && errno != ENOTDIR)
            failure = 126;
        free(path);
    }
    fprintf(stderr, "minishell: %s: %s\n", args[0],
        failure == 127 ? "command not found" : "cannot execute");
    return (failure);
}

static int run_external(char **args)
{
    pid_t pid;
    int status;

    if (recreate_envp())
        return (1);
    fflush(NULL);
    pid = fork();
    if (pid < 0)
        return (perror("minishell: fork"), 1);
    if (pid == 0)
    {
        signal(SIGINT, SIG_DFL);
        signal(SIGQUIT, SIG_DFL);
        _exit(try_exec(args));
    }
    while (waitpid(pid, &status, 0) < 0)
        if (errno != EINTR)
            return (perror("minishell: waitpid"), 1);
    if (WIFSIGNALED(status))
        return (128 + WTERMSIG(status));
    return (WIFEXITED(status) ? WEXITSTATUS(status) : 1);
}

int run_command(char **args, int *should_exit, int last_status)
{
    if (ft_strcmp(args[0], "exit") == 0)
        return (exit_command(args, should_exit, last_status));
    if (ft_strcmp(args[0], "cd") == 0)
        return (cd_command(args));
    if (ft_strcmp(args[0], "env") == 0)
    {
        if (args[1])
            return (fprintf(stderr, "minishell: env: arguments unsupported\n"), 1);
        print_env_lst();
        fflush(stdout);
        return (0);
    }
    if (!*args[0])
        return (127);
    return (run_external(args));
}
