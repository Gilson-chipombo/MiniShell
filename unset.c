/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 17:31:18 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/01/13 17:31:21 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_unset(char **cmd_args)
{
	int	i;

	i = 0;
	while (cmd_args[++i] != NULL)
	{
		if (unsetenv(cmd_args[i]) == -1)
		{
			perror("unsetenv");
			exit(EXIT_FAILURE);
		}
	}
}
