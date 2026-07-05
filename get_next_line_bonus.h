/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aluzardo <aluzardo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/29 17:14:51 by aluzardo          #+#    #+#             */
/*   Updated: 2026/06/30 12:01:17 by aluzardo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# ifndef FD_SIZE
#  define FD_SIZE 1024
# endif

# include <stdlib.h>
# include <unistd.h>

typedef struct s_buffer
{
	int		fd;
	char	buffer[BUFFER_SIZE];
}	t_buffer;

char	*get_next_line(int fd);
ssize_t	ft_strlen(char *str);
void	*ft_memmove(void *dest, const void *src, size_t n);
char	*ft_strdup(const char *src);
char	*ft_strcat(char *dest, char *src);

#endif
