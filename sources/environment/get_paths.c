/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_paths.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vkist-si <vkist-si@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/12 17:20:46 by tkomeno           #+#    #+#             */
/*   Updated: 2022/12/12 23:57:15 by vkist-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static size_t	path_count(const char *path)
{
	size_t	count;

	if (!path)
		return (0);
	count = 1;
	while (*path)
		if (*path++ == ':')
			count++;
	return (count);
}

static char	*path_component(const char *start, size_t len)
{
	char	*component;
	char	*result;

	if (len == 0)
		return (ft_strdup("./"));
	component = ft_substr(start, 0, len);
	if (!component || component[len - 1] == '/')
		return (component);
	result = ft_strjoin(component, "/");
	free(component);
	return (result);
}

int	get_paths(void)
{
	const char	*path;
	const char	*end;
	size_t		i;

	free_paths();
	path = get_env_value("PATH");
	g_var.paths = ft_calloc(path_count(path) + 1, sizeof(char *));
	if (!g_var.paths)
		return (1);
	i = 0;
	while (path)
	{
		end = ft_strchr(path, ':');
		if (!end)
			end = path + ft_strlen(path);
		g_var.paths[i] = path_component(path, end - path);
		if (!g_var.paths[i++])
		{
			free_paths();
			return (1);
		}
		if (!*end)
			break ;
		path = end + 1;
	}
	return (0);
}
