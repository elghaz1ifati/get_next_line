/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatel-gh <fatel-gh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 09:55:19 by fatel-gh          #+#    #+#             */
/*   Updated: 2026/12/18 04:12:48 by fatel-gh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_file(int fd, char *content)
{
	char	*buffer;
	ssize_t	n;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(content), NULL);
	n = 1;
	while (n > 0 && !ft_strchr(content, '\n'))
	{
		n = read(fd, buffer, BUFFER_SIZE);
		if (n < 0)
			return (free(buffer), free(content), NULL);
		buffer[n] = '\0';
		content = ft_strjoin(content, buffer);
		if (!content)
			return (free(buffer), NULL);
	}
	free(buffer);
	return (content);
}

static char	*extract_line(char *content)
{
	char	*line;
	size_t	count;
	size_t	index;

	count = 0;
	while (content[count] && content[count] != '\n')
		count++;
	if (content[count] == '\n')
		count++;
	line = malloc(count + 1);
	if (!line)
		return (NULL);
	index = 0;
	while (index < count)
	{
		line[index] = content[index];
		index++;
	}
	line[index] = '\0';
	return (line);
}

static char	*get_rest(char *content)
{
	char	*rest;
	size_t	counter;
	size_t	index;

	counter = 0;
	while (content[counter] && content[counter] != '\n')
		counter++;
	if (!content[counter])
		return (free(content), NULL);
	rest = malloc(ft_strlen(content) - counter);
	if (!rest)
		return (free(content), NULL);
	counter++;
	index = 0;
	while (content[counter])
		rest[index++] = content[counter++];
	rest[index] = '\0';
	free(content);
	return (rest);
}

static char	*get_next_line(int fd)
{
	static char	*content;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	content = read_file(fd, content);
	if (!content || !content[0])
	{
		free(content);
		content = NULL;
		return (NULL);
	}
	line = extract_line(content);
	if (!line)
	{
		free(content);
		content = NULL;
		return (NULL);
	}
	content = get_rest(content);
	return (line);
}
