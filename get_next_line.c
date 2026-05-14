/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mitrakot <mitrakot@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 10:53:35 by mitrakot          #+#    #+#             */
/*   Updated: 2026/05/14 04:02:09 by mitrakot         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "get_next_line.h"

static char	*read_and_stash(int fd, char *stash)
{
	char	*buf;
	size_t		readed_ptr;
	
	buf = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buf)
		return(NULL);
	readed_ptr = 1;
	while (!(ft_strchr(stash, '\n')) && readed_ptr)
	{
		readed_ptr = read(fd, buf, BUFFER_SIZE);
		if ((int)readed_ptr == -1)
		{
			free(buf);
			free(stash);
			return (NULL);
		}
		buf[readed_ptr] = '\0';
		stash = ft_strjoin(stash, buf);
		if (!stash || stash[0] == '\0')
		{
			free(stash);
			stash = NULL;
			break;
		}
	}
	free(buf);
	return (stash);
}

static char	*extract_line(char *stash)
{
	char	*line;
	int		i;	

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	line = ft_substr(stash, 0, i + (stash[i] == '\n'));
	return (line);
}

static char	*update_stash(char *stash)
{
	char	*new_stash;
	int		i;
	size_t	len;
	
	i = 0;
	while (stash[i] != '\n' && stash[i])
		i++;
	if (!stash[i])
	{
		free(stash);
		return (NULL); 
	}
		len = ft_strlen(stash);
		new_stash = ft_substr(stash, i + 1, len - i);
		free(stash);
		return (new_stash);
}

char *get_next_line(int fd)
{
	static	char	*stash;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_and_stash(fd, stash);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	stash = update_stash(stash);
	return (line);
}