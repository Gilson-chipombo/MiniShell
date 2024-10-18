/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 09:49:41 by fmalungo          #+#    #+#             */
/*   Updated: 2024/10/18 09:49:43 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	get_commands(char *str)
{
	char	**cmd_input;
	int		i;

	i = -1;
	cmd_input = ft_split(str, ' ');
	while (cmd_input[++i])
	{
		printf("%d -> %s\n", i + 1, cmd_input[i]);
	}
}
