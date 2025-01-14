/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 15:26:53 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/01/13 15:26:57 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	quote_checker(char *str)
{
	int	s;
	int	d;

	d = 0;
	s = 0;
	while (*str)
	{
		if (*str == '\"' || *str == '\'')
		{
			if (*str != '\'')
				s++;
			else
				d++;
		}
		str++;
	}
	if (s % 2 != 0 || d % 2 != 0)
	{
		ft_putendl_fd("bash: syntax error unclosed quote", 2);
		return (-1);
	}
	return (0);
}

int	pipe_checker(char *str)
{
	int	i;

	if (str[0] == '|')
	{
		ft_putendl_fd("bash: syntax error near unexpected token `|'", 2);
		return (-1);
	}
	i = -1;
	while (str[++i])
	{
		if (str[i] == '|')
		{
			i++;
			while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
				i++;
			if (str[i] == '|')
				return (-1);
			i--;
		}
	}
	return (0);
}

int	syntax_checker(char *str)
{
	if (quote_checker(str) == -1)
		return (-1);
	if (pipe_checker(str) == -1)
		return (-1);
	while (*str)
	{
		if (*str != ' ' && *str != '\t' && *str != '\n')
			return (0);
		str++;
	}
	return (-1);
}
