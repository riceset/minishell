/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prepare_env_lst.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vkist-si <vkist-si@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/12 17:05:49 by tkomeno           #+#    #+#             */
/*   Updated: 2022/12/12 23:30:05 by vkist-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	append_entry(const char *entry)
{
	const char	*equal;
	char		*key;
	t_env		*node;

	equal = ft_strchr(entry, '=');
	if (!equal || equal == entry)
		return (0);
	key = ft_substr(entry, 0, equal - entry);
	if (!key)
		return (1);
	node = env_cdll_lstnew(key, equal + 1);
	free(key);
	if (!node)
		return (1);
	env_cdll_lstadd_back(&g_var.env_lst, node);
	return (0);
}

int	prepare_env_lst(char **envp)
{
	int	i;

	free_env_lst();
	g_var.env_lst = env_cdll_lstinit();
	if (!g_var.env_lst)
		return (1);
	i = 0;
	while (envp && envp[i])
	{
		if (append_entry(envp[i++]))
		{
			free_env_lst();
			return (1);
		}
	}
	return (0);
}
