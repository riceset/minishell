/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_line.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tkomeno <tkomeno@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/12 17:42:50 by tkomeno           #+#    #+#             */
/*   Updated: 2022/12/12 17:43:04 by tkomeno          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	read_line(void)
{
	size_t	capacity;
	ssize_t	length;

	g_var.line = NULL;
	if (isatty(STDIN_FILENO))
	{
		g_var.line = readline("minishell$ ");
		if (g_var.line && *g_var.line)
			add_history(g_var.line);
		return ;
	}
	capacity = 0;
	length = getline(&g_var.line, &capacity, stdin);
	if (length < 0)
	{
		free(g_var.line);
		g_var.line = NULL;
	}
	else if (length && g_var.line[length - 1] == '\n')
		g_var.line[length - 1] = '\0';
}
