/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vkist-si <vkist-si@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/12 16:40:58 by tkomeno           #+#    #+#             */
/*   Updated: 2022/12/13 16:06:31 by tkomeno          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_var	g_var;

static void	cleanup(void)
{
	free(g_var.line);
	free_env_lst();
	free_paths();
	free_envp();
	clear_history();
}

int	main(int argc, char **argv, char **envp)
{
	char	**args;
	int		status;
	int		should_exit;

	if (argc != 1 || !argv[0])
		return (1);
	if (prepare_env_lst(envp) || get_paths())
		return (cleanup(), 1);
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	status = 0;
	should_exit = 0;
	while (!should_exit)
	{
		read_line();
		if (!g_var.line)
			break ;
		args = parse_words(g_var.line);
		if (!args)
			status = 2;
		else if (args[0])
			status = run_command(args, &should_exit, status);
		ft_matrixfree(args);
		free(g_var.line);
		g_var.line = NULL;
	}
	cleanup();
	return (status);
}
