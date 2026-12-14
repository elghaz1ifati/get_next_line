/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatel-gh <fatel-gh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 12:51:01 by fatel-gh          #+#    #+#             */
/*   Updated: 2026/12/09 12:51:20 by fatel-gh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	len(const char *str)
{
	size_t	s;

	s = 0;
	if (!str)
		return (0);
	while (str[s])
		s++;
	return (s);
}

char	*search(char *str, int c)
{
	size_t	s;

	s = 0;
	if (!str)
		return (NULL);
	while (str[s])
	{
		if (str[s] == c)
			return (&str[s]);
		s++;
	}
	return (NULL);
}

char	*join(char *str1, char *str2)
{
	char	*join;
	size_t	s1;
	size_t	s2;

	s1 = 0;
	s2 = 0;
	join = malloc(len(str1) + len(str2) + 1);
	if (!join)
		return (NULL);
	while (str1 && str1[s1])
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

char	*sub(char *str, size_t start, size_t length)
{
	char	*sub;
	size_t	slen;
	size_t	s;

	if (!str)
		return (NULL);
	slen = len(str);
	if (start >= slen)
		length = 0;
	else if (length > slen - start)
		length = slen - start;
	sub = malloc(length + 1);
	if (!sub)
		return (NULL);
	s = 0;
	while (s < length)
	{
		sub[s] = str[s + start];
		s++;
	}
	sub[s] = '\0';
	return (sub);
}
