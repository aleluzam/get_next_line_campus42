/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aluzardo <aluzardo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/13 21:07:34 by aluzardo          #+#    #+#             */
/*   Updated: 2026/07/01 11:47:45 by aluzardo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static int	find_n_stash(char *stash)
{
	int	i;

	i = 0;
	if (stash == NULL)
		return (-1);
	while (stash[i])
	{
		if (stash[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

static char	*fill_line(char **stash)
{
	int		n;
	char	*line;

	n = find_n_stash(*stash);
	if (n == -1)
	{
		line = *stash;
		*stash = NULL;
		return (line);
	}
	line = malloc(sizeof(char) * (n + 2));
	if (!line)
		return (NULL);
	line = ft_memmove(line, *stash, n + 2);
	line[n + 1] = '\0';
	*stash = ft_memmove(*stash, *stash + n + 1, ft_strlen(*stash + n + 1) + 1);
	return (line);
}

static char	*fill_stash(char *stash, char *new_str)
{
	char	*tmp;

	if (!stash)
		tmp = ft_strdup("");
	else
	{
		tmp = ft_strdup((const char *)stash);
		free(stash);
	}
	if (!tmp)
		return (NULL);
	stash = malloc(sizeof(char) * (ft_strlen(tmp) + ft_strlen(new_str)) + 1);
	if (!stash)
	{
		free(tmp);
		return (NULL);
	}
	stash[0] = '\0';
	stash = ft_strcat(stash, tmp);
	stash = ft_strcat(stash, new_str);
	free(tmp);
	return (stash);
}

static char	*get_line(char **stash)
{
	if (!*stash || **stash == '\0')
	{
		free(*stash);
		*stash = NULL;
		return (NULL);
	}
	return (fill_line(stash));
}

char	*get_next_line(int fd)
{
	static char	*stash[FD_SIZE];
	ssize_t		n_bytes;
	char		buffer[BUFFER_SIZE + 1];

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	n_bytes = 1;
	while (find_n_stash(stash[fd]) == -1 && n_bytes > 0)
	{
		n_bytes = read(fd, buffer, BUFFER_SIZE);
		if (n_bytes < 0)
		{
			free(stash[fd]);
			stash[fd] = NULL;
			return (NULL);
		}
		buffer[n_bytes] = '\0';
		stash[fd] = fill_stash(stash[fd], buffer);
		if (!stash[fd])
			return (NULL);
	}
	return (get_line(&stash[fd]));
}
