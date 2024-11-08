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

void	echo_feat(t_shell *data)
{
	int i;
	// int	x;

	i = -1;
	while (data->echo_args[++i])
	{
		// if (data->echo_args[i] == '$')
		// {
		// 	x = 0;

		// }
		ft_putchar_fd(data->echo_args[i], 1);
	}
	ft_putchar_fd('\n', 1);
}