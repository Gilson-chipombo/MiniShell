/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 11:12:29 by fmalungo          #+#    #+#             */
/*   Updated: 2024/12/04 11:12:34 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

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

int	args_count(t_shell *data)
{
	int		counter;
	int		flag;
	char	*str;

	counter = 0;
	flag = 0;
	str = data->cmd_input;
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
