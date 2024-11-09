/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 17:12:37 by gbravo-f          #+#    #+#             */
/*   Updated: 2024/11/09 18:45:54 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

void	ft_unset(char **comand)
{
	int			i;
	int			j;
	int			pos;
	char		*var;
	extern char	**environ;

	i = -1;
	pos = 0;
	while (comand[++pos] != NULL)
	{
		var = comand[pos];
		while (environ[++i] != NULL)
		{
			if (ft_strncmp(environ[i], var, ft_strlen(var)) == 0
				&& environ[i][ft_strlen(var)] == '=')
			{
				j = i;
				while (environ[i] != NULL)
					environ[i++] = environ[++j];
			}
		}
		i = -1;
	}
}
