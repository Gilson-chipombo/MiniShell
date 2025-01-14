/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/07 12:29:08 by fmalungo          #+#    #+#             */
/*   Updated: 2024/12/07 12:29:11 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	token_size(t_token *list)
{
	int	len;

	len = 0;
	while (list != NULL)
	{
		len++;
		list = list->node;
	}
	return (len);
}

int	ft_is_empty(char *str)
{
	int	i;

	i = -1;
	if (!*str)
		return (1);
	while (str[++i])
		if (!ft_isspace(str[i]))
			return (0);
	return (1);
}

static char	*escape_quote(char **str)
{
	char	q;
	char	*tmp;

	tmp = *str;
	q = *tmp;
	tmp = ft_strchr((tmp + 1), q);
	*str = tmp;
	return (tmp);
}

int	args_count(char *str)
{
	int		counter;
	int		flag;

	counter = 0;
	flag = 0;
	while (*str)
	{
		if ((*str == '"' || *str == '\'') && escape_quote(&str) == NULL)
			return (-1);
		if ((*str != ' ' || *str != '\n' || *str != '\t' || *str != '\v')
			&& flag == 0)
		{
			flag = 1;
			counter++;
		}
		else if (*str == ' ' || *str == '\n' || *str == '\t' || *str == '\v')
			flag = 0;
		if (*str == ' ' || *str == '\n' || *str == '\t' || *str == '\v')
			while (*str == ' ' || *str == '\n' || *str == '\t' || *str == '\v')
				str++;
		else
			str++;
	}
	return (counter);
}
