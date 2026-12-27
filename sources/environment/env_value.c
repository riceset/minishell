#include "minishell.h"

static t_env *find_entry(const char *key)
{
    t_env *node = g_var.env_lst;

    while (node && !node->is_sentinel)
    {
        if (ft_strcmp(node->key, key) == 0)
            return (node);
        node = node->next;
    }
    return (NULL);
}

const char *get_env_value(const char *key)
{
    t_env *node = find_entry(key);

    if (node)
        return (node->value);
    return (NULL);
}

int set_env_value(const char *key, const char *value)
{
    t_env *node;
    char *copy;

    if (!g_var.env_lst || !key || !value)
        return (1);
    node = find_entry(key);
    if (node)
    {
        copy = ft_strdup(value);
        if (!copy)
            return (1);
        free(node->value);
        node->value = copy;
        return (0);
    }
    node = env_cdll_lstnew(key, value);
    if (!node)
        return (1);
    env_cdll_lstadd_back(&g_var.env_lst, node);
    return (0);
}
