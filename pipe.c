/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/16 12:15:05 by gbravo-f          #+#    #+#             */
/*   Updated: 2024/11/16 12:15:08 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

void	pipe_handler(t_shell *data)
{
	int	pipefd[2];
	int	n_pipes;
	int	i;
	//int	j;
	pid_t	pid;

	i = -1;
	//j = -1;
	n_pipes = 0;
	data->aux = ft_split(data->cmd_input, '|');
	while (data->cmd_args[++i] != NULL)
		if (ft_strcmp(data->cmd_args[i], "|") == 0)
			n_pipes++;
	i = -1;
	//while (++j < n_pipes)
	{
		while (data->aux[++i])
			;
		data->cmd_args = ft_split2(data->aux[0]);
		data->filename = ft_strtrim(data->aux[i - 1], " ");

		pipe(pipefd);
		pid = fork();
		if (pid == 0)
		{
			printf("\n\nPID = %d", pid);
			printf("\n\nPROCESSO FILHO\n\n");
			close(pipefd[0]);
			dup2(pipefd[1], STDOUT_FILENO);
			close(pipefd[1]);
			//ft_execve(data);
		}else{
			close(pipefd[1]);
			waitpid(pid, NULL, 0);
			printf("\n\nPID = %d", pid);
			printf("\n\nPROCESSO PAI\n\n");
			dup2(pipefd[0], STDOUT_FILENO);
			close(pipefd[0]);
			// ft_execve(data);
		}
	}
	return ;
}
