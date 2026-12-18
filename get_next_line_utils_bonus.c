/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatel-gh <fatel-gh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 12:51:01 by fatel-gh          #+#    #+#             */
/*   Updated: 2026/12/18 03:50:34 by fatel-gh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(char *str)
{
	size_t	s;

	s = 0;
	if (!str)
		return (0);
	while (str[s])
		s++;
	return (s);
}

char	*ft_strchr(char *str, int c)
{
	size_t	s;

	s = 0;
	if (!str)
		return (NULL);
	while (str[s])
	{
		if (str[s] == (char)c)
			return (&str[s]);
		s++;
	}
	return (NULL);
}

char	*ft_strjoin(char *str1, char *str2)
{
	char	*join;
	size_t	s1;
	size_t	s2;

	join = malloc((ft_strlen(str1) + ft_strlen(str2)) + 1);
	if (!join)
		return (free(str1), NULL);
	s1 = 0;
	s2 = 0;
	while (str1 && str1[s1])
	{
		join[s1] = str1[s1];
		s1++;
	}
	while (str2[s2])
	{
		join[s1 + s2] = str2[s2];
		s2++;
	}
	join[s1 + s2] = '\0';
	free(str1);
	return (join);
}
