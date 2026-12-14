/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatel-gh <fatel-gh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 09:55:28 by fatel-gh          #+#    #+#             */
/*   Updated: 2026/12/14 14:43:53 by fatel-gh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*read_loop(int file_des, char *left_over, char *buffer)
{
	char	*temp;
	ssize_t	bytes_read;

	bytes_read = 1;
	while (bytes_read > 0 && search(left_over, '\n') == NULL)
	{
		bytes_read = read(file_des, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(buffer);
			free(left_over);
			return (NULL);
		}
		buffer[bytes_read] = '\0';
		temp = join(left_over, buffer);
		free(left_over);
		left_over = temp;
		if (!left_over)
		{
			free(buffer);
			return (NULL);
		}
	}
	free(buffer);
	return (left_over);
}

static char	*read_fill(int file_des, char *left_over)
{
	char	*buffer;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	left_over = read_loop(file_des, left_over, buffer);
	if (!left_over || left_over[0] == '\0')
	{
		free(left_over);
		return (NULL);
	}
	return (left_over);
}

static char	*extract(char *left_over)
{
	char	*newline;
	size_t	line_length;

	newline = search(left_over, '\n');
	if (newline)
		line_length = (newline - left_over) + 1;
	else
		line_length = len(left_over);
	return (sub(left_over, 0, line_length));
}

static char	*finish_line(char *left_over, char **line)
{
	char	*rest;

	rest = sub(left_over, len(*line), len(left_over));
	free(left_over);
	if (!rest)
	{
		free(*line);
		*line = NULL;
		return (NULL);
	}
	if (rest[0] == '\0')
	{
		free(rest);
		rest = NULL;
	}
	return (rest);
}

char	*get_next_line(int file_des)
{
	static char	*left_over[1024];
	char		*line;

	if (file_des < 0 || file_des >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	left_over[file_des] = read_fill(file_des, left_over[file_des]);
	if (!left_over[file_des])
		return (NULL);
	line = extract(left_over[file_des]);
	if (!line)
	{
		free(left_over[file_des]);
		left_over[file_des] = NULL;
		return (NULL);
	}
	left_over[file_des] = finish_line(left_over[file_des], &line);
	if (!line)
		return (NULL);
	return (line);
}
