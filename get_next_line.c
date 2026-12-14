/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatel-gh <fatel-gh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 09:55:19 by fatel-gh          #+#    #+#             */
/*   Updated: 2026/12/14 14:41:19 by fatel-gh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_loop(int file_des, char *left_over, char *buff)
{
	ssize_t	bytes_read;
	char	*temp;

	bytes_read = 1;
	while (bytes_read > 0 && search_nl(left_over, '\n') == NULL)
	{
		bytes_read = read(file_des, buff, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(buff);
			free(left_over);
			return (NULL);
		}
		buff[bytes_read] = '\0';
		temp = join(left_over, buff);
		free(left_over);
		left_over = temp;
		if (left_over == NULL)
		{
			free(buff);
			return (NULL);
		}
	}
	free(buff);
	return (left_over);
}

char	*read_fill(int file_des, char *left_over)
{
	char	*buff;

	buff = malloc(BUFFER_SIZE + 1);
	if (buff == NULL)
	{
		free(left_over);
		return (NULL);
	}
	left_over = read_loop(file_des, left_over, buff);
	if ((left_over == NULL) || (left_over[0] == '\0'))
	{
		free(left_over);
		return (NULL);
	}
	return (left_over);
}

char	*extract(char *left_over)
{
	char	*nl;
	size_t	line_length;

	line_length = 0;
	nl = search_nl(left_over, '\n');
	if (nl != NULL)
		line_length = (nl - left_over) + 1;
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
	static char	*left_over;
	char		*line;

	if (file_des < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	left_over = read_fill(file_des, left_over);
	if (left_over == NULL)
		return (NULL);
	line = extract(left_over);
	if (line == NULL)
	{
		free(left_over);
		left_over = NULL;
		return (NULL);
	}
	left_over = finish_line(left_over, &line);
	if (line == NULL)
		return (NULL);
	return (line);
}
