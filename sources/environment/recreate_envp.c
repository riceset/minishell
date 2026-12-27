/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   recreate_envp.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vkist-si <vkist-si@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/11/30 23:31:28 by vkist-si          #+#    #+#             */
/*   Updated: 2022/12/12 22:55:57 by vkist-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_envp(void)
{
	ft_matrixfree(g_var.envp);
	g_var.envp = NULL;
}

int	recreate_envp(void)
{
	char	**envp;
	t_env	*trav;
	size_t	i;

	envp = ft_calloc(env_cdll_lstsize(g_var.env_lst) + 1, sizeof(char *));
	if (!envp)
		return (1);
	i = 0;
	trav = g_var.env_lst;
	while (trav && !trav->is_sentinel)
	{
		envp[i] = join_three(trav->key, "=", trav->value);
		if (!envp[i++])
		{
			ft_matrixfree(envp);
			return (1);
		}
		trav = trav->next;
	}
	free_envp();
	g_var.envp = envp;
	return (0);
}
