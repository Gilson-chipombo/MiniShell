/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 12:59:39 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/01/14 12:59:41 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_exit(t_shell *data)
{
	int	i;

	i = -1;
	printf("exit\n");
	if (data->cmd_args[1])
	{
		while (data->cmd_args[1][++i] != '\0')
		{
			if (!isdigit(data->cmd_args[1][i]) && data->cmd_args[1][i] != '-'
				&& data->cmd_args[1][i] != '+')
			{
				data->status->exit_status = 255;
				ft_putendl_fd("exit: numeric argument required", 2);
				break ;
			}
		}
		if (data->status->exit_status != 255)
			data->status->exit_status = atoi(data->cmd_args[1]);
	}
	exit(data->status->exit_status);
}
