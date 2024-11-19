/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 09:49:41 by fmalungo          #+#    #+#             */
/*   Updated: 2024/11/09 16:59:15 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_execve(t_shell *data)
{
	int	x;

	data->exec_path = add_char_into_matrix(ft_split(getenv("PATH"), ':'),
			data->cmd_args[0]);
	x = -1;
	while (data->exec_path[++x])
		execve(data->exec_path[x], data->cmd_args, data->envp);
	printf("%s: command not found\n", data->cmd_args[0]);
	exit_feat(data, 1);
}
int	is_builtin(t_shell *data)
{
	if (ft_strncmp("cd", data->cmd_args[0], 3) == 0)
	{
		if (data->cmd_args[1][0] == '\0' || data->cmd_args[1][0] == ';')
			return (1);
		if (chdir(data->cmd_args[1]) == -1)
		{
			ft_putstr_fd("bash: cd: ", 1);
			perror(data->cmd_args[1]);
		}
		return (1);
	}
	if (ft_strncmp(data->cmd_input, "export", 8) == 0)
	{
		show_export();
		return (1);
	}
	if (ft_strncmp("export", data->cmd_args[0], 7) == 0)
	{
		ft_export(data->cmd_args);
		return (1);
	}
	if (ft_strncmp("unset", data->cmd_args[0], 6) == 0)
	{
		ft_unset(data->cmd_args);
		return (1);
	}
	if (ft_strncmp("env", data->cmd_args[0], 4) == 0)
	{
		sh_env();
		return (1);
	}
	if (ft_strncmp(data->cmd_args[0], "history", 8) == 0)
	{
		print_history();
		return (1);
	}
	if (ft_strncmp(data->cmd_args[0], "exit", 5) == 0)
		exit_feat(data, 1);
	return (0);
}

void	get_commands(t_shell *data)
{
	if (*data->cmd_input == '\0')
		return ;
	input_handler(data);
	if (is_builtin(data) != 1)
	{
		data->new_process = fork();
		if (data->new_process == 0)
		{
			if (data->is_redirect == true)
				redirection_verify(data);
			if (data->is_pipe == true)
				pipe_handler(data);
			ft_execve(data);
		}
		else
			wait(NULL);
	}
}
