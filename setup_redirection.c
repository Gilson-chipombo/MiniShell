/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup_redirection.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/28 18:05:25 by gbravo-f          #+#    #+#             */
/*   Updated: 2024/11/28 18:05:28 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	cleanup_and_wait(t_Shell *shell)
{
	int	i;

	i = -1;
	while (++i < shell->num_pipes)
	{
		close(shell->pipe_fds[i][0]);
		close(shell->pipe_fds[i][1]);
	}
	i = -1;
	while (++i < shell->num_commands)
		wait(NULL);
}

void	setup_input_redirection(t_command *cmd, int i, t_Shell *shell)
{
	int	input_fd;

	if (cmd->redirects.input_file)
	{
		input_fd = open(cmd->redirects.input_file, O_RDONLY);
		if (input_fd == -1)
			exit(EXIT_FAILURE);
		dup2(input_fd, STDIN_FILENO);
		close(input_fd);
	}
	else if (i > 0)
		dup2(shell->pipe_fds[i - 1][0], STDIN_FILENO);
}

void	setup_output_redirection(t_command *cmd, int i, t_Shell *shell)
{
	int	flags;
	int	output_fd;

	if (cmd->redirects.output_file)
	{
		if (cmd->redirects.append_output)
			flags = O_APPEND;
		else
			flags = O_TRUNC;
		output_fd = open(cmd->redirects.output_file, O_WRONLY | O_CREAT | flags,
				0644);
		if (output_fd == -1)
			exit(EXIT_FAILURE);
		dup2(output_fd, STDOUT_FILENO);
		close(output_fd);
	}
	else if (i < shell->num_pipes)
		dup2(shell->pipe_fds[i][1], STDOUT_FILENO);
}
