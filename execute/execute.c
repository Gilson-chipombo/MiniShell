/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 18:47:40 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/01/13 18:47:42 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	execute(t_shell *data, t_shell *main_data)
{
	int	x;

	redirection(data);
	if (ft_strncmp(data->cmd_args[0], "export", 6) == 0)
	{
		ft_export(data);
		exit(0);
	}
	data->exec_path = add_char_into_matrix(ft_split(getenv("PATH"), ':'),
			data->cmd_args[0]);
	x = -1;
	execve(data->cmd_args[0], data->cmd_args, main_data->envp);
	while (data->exec_path[++x])
		execve(data->exec_path[x], data->cmd_args, main_data->envp);
	ft_putstr_fd(data->cmd_args[0], 2);
	ft_putendl_fd(": command not found", 2);
	free_matrix(data->exec_path);
	exit(EXIT_FAILURE);
}
