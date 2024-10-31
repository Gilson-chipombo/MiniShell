/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 02:03:01 by fmalungo          #+#    #+#             */
/*   Updated: 2024/05/18 03:35:09 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

static int	function_1(const char *str)
{
	int	counter;
	int	warn;

	counter = 0;
	warn = 0;
	while (*str)
	{
		if ((*str != ' ' || *str != '\n' || *str != '\t' || *str != '\v')
			&& warn == 0)
		{
			warn = 1;
			counter++;
		}
		else if (*str == ' ' || *str == '\n' || *str == '\t' || *str == '\v')
			warn = 0;
		str++;
	}
	return (counter);
}

static char	*function_2(const char *str, int start, int end)
{
	char	*rtn;
	int		i;

	rtn = (char *)malloc(sizeof(char) * ((end - start) + 1));
	i = 0;
	while (start < end)
		rtn[i++] = str[start++];
	rtn[i] = 0;
	return (rtn);
}

static int	function_3(const char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

static int	ft_charcmp(char c)
{
	if (c == ' ' || c == '\n' || c == '\t' || c == '\v')
		return (0);
	return (1);
}

char	**ft_split2(char const *s)
{
	char	**out;
	int		i;
	int		start;
	int		j;

	if (!s)
		return (NULL);
	out = (char **)malloc(sizeof(char *) * (function_1(s) + 1));
	if (!out)
		return (NULL);
	start = -1;
	i = -1;
	j = 0;
	while (++i <= function_3(s))
	{
		if (ft_charcmp(s[i]) != 0 && start < 0)
			start = i;
		else if (start >= 0 && (ft_charcmp(s[i]) == 0 || i == function_3(s)))
		{
			out[j++] = function_2(s, start, i);
			start = -1;
		}
	}
	out[j] = 0;
	return (out);
}
