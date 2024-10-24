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

void	get_commands(t_shell *data)
{
	input_handler(data);
	data->new_process = fork();
	if (data->new_process == 0)
	{
		if (ft_strncmp("/bin/", data->cmd_args[0], 5) != 0)
			data->exec_path = ft_strjoin("/bin/", data->cmd_args[0]);
		else
			data->exec_path = data->cmd_args[0];
		execve(data->exec_path, data->cmd_args, data->envp);
	}
	else
		wait(NULL);
}
