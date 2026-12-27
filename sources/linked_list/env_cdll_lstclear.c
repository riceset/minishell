/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_cdll_lstclear.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vkist-si <vkist-si@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/08 14:21:55 by tkomeno           #+#    #+#             */
/*   Updated: 2022/12/12 23:53:59 by vkist-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cdll.h"

static void	free_node(t_env *node)
{
	free(node->key);
	free(node->value);
	free(node);
}

void	env_cdll_lstclear(t_env **head)
{
	t_env	*node;
	t_env	*next;

	if (!head || !*head)
		return ;
	node = *head;
	while (!node->is_sentinel)
	{
		next = node->next;
		free_node(node);
		node = next;
	}
	free_node(node);
	*head = NULL;
}
