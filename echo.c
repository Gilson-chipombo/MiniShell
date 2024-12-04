/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 09:29:50 by fmalungo          #+#    #+#             */
/*   Updated: 2024/11/08 09:29:53 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*echo_quote_checker(char *str)
{
	int		counter;
	char	q;
	char	*tmp;

	counter = 0;
	tmp = str;
	while (*str)
	{
		// write(1, "Cheguei pra valer\n", 19);
		if (*str == '\"' || *str == '\'')
		{
			counter++;
			if (counter % 2 != 0)
				q = *str;
			else if (q != *str)
				return (NULL);
		}
		str++;
	}
	if (counter % 2 != 0 && counter != 0)
		return (NULL);
	return (tmp);
}

// void	get_echo_args(char *str)
// {

// }

void	echo_feat(t_shell *data)
{
	bool	n;

	n = false;
	// printf("%s\n", data->cmd_input);
	// get_echo_args(data->cmd_input);
	while (*data->cmd_input != '\0')
	{
		ft_putchar_fd(*data->cmd_input, 1);
		data->cmd_input++;
	}
	if (!n)
		ft_putchar_fd('\n', 1);
}
