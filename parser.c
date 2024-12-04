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

bool	quote_checker(char *str)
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
