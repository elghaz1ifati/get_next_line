/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatel-gh <fatel-gh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 10:26:23 by fatel-gh          #+#    #+#             */
/*   Updated: 2026/12/09 11:53:18 by fatel-gh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>

size_t	ft_strlen(const char *str)
{
	size_t	s;

	s = 0;
	while (str[s])
		s++;
	return (s);
}

char	*search(char *str, int c)
{
	size_t	s;

	s = 0;
	while (str[s])
	{
		if (str[s] == c)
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

	s1 = 0;
	s2 = 0;
	join = malloc(ft_strlen(str1) + ft_strlen(str2) + 1);
	if (!join)
		return (NULL);
	while (str1[s1])
	{
		join[s1] = str1[s1];
		s1++;
	}
	while (str2[s2])
	{
		join[s1] = str2[s2];
		s1++;
		s2++;
	}
	join[s1] = '\0';
	return (join);
}

char	*ft_substr(char *str, size_t start, size_t len)
{
	char	*sub;
	size_t	slen;
	size_t	s;

	if (!str)
		return (NULL);
	slen = ft_strlen(str);
	if (start >= slen)
		len = 0;
	else if (len > slen - start)
		len = slen - start;
	sub = malloc(len + 1);
	if (!sub)
		return (NULL);
	s = 0;
	while (s < len)
	{
		sub[s] = str[s + start];
		s++;
	}
	sub[s] = '\0';
	return (sub);
}
