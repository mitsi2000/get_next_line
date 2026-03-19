/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mitrakot <mitrakot@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 11:36:39 by mitrakot          #+#    #+#             */
/*   Updated: 2026/03/19 17:06:46 by mitrakot         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t  ft_strlen(const char *s)
{
    size_t  len;

    len = 0;
    if (!s)
        return (len);
    while(s[len] != '\0')
    {
        len++;
    }
    
    return (len);
}

char    *ft_strchr(const char *s, int c)
{
    int i;

    i = 0;
    if (!s)
        return (NULL);
    while (s[i] != '\0')
    {
        if (s[i] == (char)c)
            return ((char *)(s+i));
        i++;
    }
    if (s[i] == (char)c)
        return ((char *)(s+i));
    else
        return (NULL);
}

char *ft_strjoin(char const *s1, char const *s2)
{
    char    *dest;
    size_t  i;
    size_t  j;

    if (!s1 && !s2)
        return (NULL);
    if (!s1)
        return(ft_strdup(s2));
    if(!s2)
        return (ft_strdup(s1));
    dest = malloc (ft_strlen(s1) + ft_strlen(s2) + 1);
    if(!dest)
        return (NULL);
    i = 0;
    j = 0;
    while (s1[i] != '\0')
        dest[j++] = s1[i++];
    i = 0;
    while (s2[i] != '\0')
        dest[j++] = s2[i++];
    dest[j] = '\0';
    return (dest);
}

char *ft_substr(char const *s, unsigned int start,size_t len)
{
    char	*dest;
    size_t	i;

    if (!s)
        return (NULL);
    if (ft_strlen(s) < (size_t)start)
        return (ft_strdup(""));
    if (len > ft_strlen(s + start))
        len = ft_strlen(s + start);
    dest = malloc(len + 1);
    if (!dest)
        return (NULL);
    i = 0;
    while (i < len)
    {
        dest[i] = s[start + i];
        i++;
    }
    dest[i] = '\0';
    return (dest);
}

char *ft_strdup(const char *s)
{
    char    *dest;
    size_t  i;

    if (!s)
        return (NULL);
    i = 0;
    dest = malloc(ft_strlen(s) + 1 );
    if(!dest)
        return(NULL);
    while (i < ft_strlen(s))
    {
        dest[i] = s[i];
        i++;
    }
    dest[i] = '\0';
    return (dest);
}