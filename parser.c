/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/28 09:26:00 by fmalungo          #+#    #+#             */
/*   Updated: 2024/10/28 09:26:02 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool	quote_checker(char *str)
{
	int		counter;
	char	q;

	counter = 0;
	while (*str)
	{
		if (*str == '\"' || *str == '\'')
		{
			counter++;
			if (counter % 2 != 0)
				q = *str;
			else if (q != *str)
				return (false);
		}
		str++;
	}
	if (counter % 2 != 0 && counter != 0)
		return (false);
	return (true);
}

void	swap_value_and_rm_quote(char *str)
{
	char	*new_value;

	new_value = ft_strdup(ft_strtrim(str, "\"\'"));
	ft_strlcpy(str, new_value, ft_strlen(new_value) + 1);
	free(new_value);
}

void	parser(t_shell *data)
{
	int	y;

	y = -1;
	while (data->cmd_args[++y])
	{
		if (y != 0 && ft_strncmp(data->cmd_args[0], "echo", 5) == 0)
		{
			data->echo_args = echo_quote_checker(ft_strchr(data->cmd_input,
						' ') + 1);
		}
		else
		{
			if (quote_checker(data->cmd_args[y]) == false)
			{
				printf("Quote Error\n");
			}
			else if ((ft_strchr(data->cmd_args[y], '\'') != NULL)
						|| (ft_strchr(data->cmd_args[y], '\"') != NULL))
				swap_value_and_rm_quote(data->cmd_args[y]);
		}
	}
}
