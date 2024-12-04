/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtok.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 09:38:51 by gbravo-f          #+#    #+#             */
/*   Updated: 2024/12/03 09:39:04 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

char	*skip_delimiters(char *str, const char *delim)
{
	while (*str && strchr(delim, *str))
		str++;
	return (str);
}

char	*find_token(char *start, const char *delim)
{
	char	*end;

	end = start;
	while (*end && !strchr(delim, *end))
		end++;
	if (*end != '\0')
		*end = '\0';
	return (end);
}

char	*ft_strtok(char *str, const char *delim)
{
	static char	*last = NULL;
	char		*start;

	if (str != NULL)
		last = str;
	if (last == NULL)
		return (NULL);
	last = skip_delimiters(last, delim);
	if (*last == '\0')
	{
		last = NULL;
		return (NULL);
	}
	start = last;
	last = find_token(start, delim) + 1;
	return (start);
}
