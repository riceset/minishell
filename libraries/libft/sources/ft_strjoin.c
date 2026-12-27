/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vkist-si <vkist-si@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/04/13 15:11:53 by tkomeno           #+#    #+#             */
/*   Updated: 2022/12/13 00:00:40 by vkist-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdint.h>

char	*ft_strjoin(const char *s1, const char *s2)
{
	char	*joined;
	size_t	left;
	size_t	right;

	if (!s1 && !s2)
		return (NULL);
	if (!s1)
		return (ft_strdup(s2));
	if (!s2)
		return (ft_strdup(s1));
	left = ft_strlen(s1);
	right = ft_strlen(s2);
	if (left == SIZE_MAX || right > SIZE_MAX - left - 1)
		return (NULL);
	joined = malloc(left + right + 1);
	if (!joined)
		return (NULL);
	ft_memcpy(joined, s1, left);
	ft_memcpy(joined + left, s2, right + 1);
	return (joined);
}
