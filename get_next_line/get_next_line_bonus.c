/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 15:48:04 by zalkhali          #+#    #+#             */
/*   Updated: 2024/10/31 17:35:46 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*fill_buffer(int fd, char *left_char, char *buffer)
{
	char	*tmp;
	ssize_t	bytes_read;

	bytes_read = 1;
	while (bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free(left_char), NULL);
		else if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		if (!left_char)
			left_char = ft_strdup("");
		tmp = left_char;
		left_char = ft_strjoin(tmp, buffer);
		free(tmp);
		tmp = NULL;
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	return (left_char);
}

static char	*set_line(char *line_buffer)
{
	char	*left_char;
	ssize_t	i;

	i = 0;
	while (line_buffer[i] != '\n' && line_buffer[i] != '\0')
		i++;
	if (line_buffer[i] == '\0' || line_buffer[1] == '\0')
		return (NULL);
	left_char = ft_substr(line_buffer, i + 1, ft_strlen(line_buffer) - 1);
	if (*left_char == '\0')
	{
		free(left_char);
		left_char = NULL;
	}
	line_buffer[i + 1] = '\0';
	return (left_char);
}

char	*get_next_line(int fd)
{
	static char	*left_char[MAX_FD];
	char		*buffer;
	char		*line;

	buffer = malloc(BUFFER_SIZE + 1 * sizeof(char));
	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		free(buffer);
		free(left_char[fd]);
		buffer = NULL;
		left_char[fd] = NULL;
		return (NULL);
	}
	line = fill_buffer(fd, left_char[fd], buffer);
	free(buffer);
	buffer = NULL;
	if (!line)
	{
		left_char[fd] = NULL;
		return (NULL);
	}
	left_char[fd] = set_line(line);
	return (line);
}
