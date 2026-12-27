/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vkist-si <vkist-si@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/11/12 20:39:16 by tkomeno           #+#    #+#             */
/*   Updated: 2022/12/13 16:06:20 by tkomeno          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "cdll.h"
# include "libft.h"
# include <stdio.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdlib.h>
# include <sys/wait.h>
# include <unistd.h>

typedef struct s_var
{
	char		*line;
	t_env		*env_lst;
	char		**envp;
	char		**paths;
	char		**tokens;
}				t_var;

extern t_var	g_var;

int				prepare_env_lst(char **envp);
void			free_env_lst(void);
void			print_env_lst(void);
int				get_paths(void);
void			free_paths(void);
void			print_paths(void);
void			read_line(void);
char			*join_three(const char *s1, const char *s2, const char *s3);
int				recreate_envp(void);
void			free_envp(void);
const char		*get_env_value(const char *key);
int				set_env_value(const char *key, const char *value);
char			**parse_words(const char *line);
int				run_command(char **args, int *should_exit, int last_status);

#endif
