/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatel-gh <fatel-gh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 10:26:23 by fatel-gh          #+#    #+#             */
/*   Updated: 2026/12/14 12:32:40 by fatel-gh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	len(const char *str)
{
	size_t	s;

	if (!str)
		return(NULL);
	s = 0;
	while (str[s])
		s++;
	return (s);
}

char	*search_nl(char *str, int c)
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
	char	*joined;
	size_t	s1;
	size_t	s2;

	s1 = 0;
	s2 = 0;
	joined = malloc(len(str1) + len(str2) + 1);
	if (!joined)
		return (NULL);
	while (!str1 && str1[s1])
	{
		joined[s1] = str1[s1];
		s1++;
	}
	while (str2[s2])
	{
		joined[s1] = str2[s2];
		s1++;
		s2++;
	}
	joined[s1] = '\0';
	return (joined);
}

char	*sub(char *str, size_t start, size_t length)
{
	char	*substracted;
	size_t	slen;
	size_t	s;

	if (!str)
		return (NULL);
	slen = len(str);
	if (start >= slen)
		length = 0;
	else if (length > slen - start)
		length = slen - start;
	substracted = malloc(length + 1);
	if (!substracted)
		return (NULL);
	s = 0;
	while (s < length)
	{
		substracted[s] = str[s + start];
		s++;
	}
	substracted[s] = '\0';
	return (substracted);
}
