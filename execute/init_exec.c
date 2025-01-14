/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/09 21:40:42 by fmalungo          #+#    #+#             */
/*   Updated: 2024/12/09 21:40:44 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	handle_redirection(t_shell *exec, t_token **matrix, t_vars *var)
{
	if (ft_strcmp(matrix[var->y]->token, "<") == 0)
		exec->infile = matrix[++var->y]->token;
	else if (ft_strcmp(matrix[var->y]->token, ">") == 0)
	{
		exec->outfile = matrix[++var->y]->token;
		open(exec->outfile, O_WRONLY | O_CREAT, 0644);
		exec->append_outfile = false;
	}
	else if (ft_strcmp(matrix[var->y]->token, ">>") == 0)
	{
		exec->outfile = matrix[++var->y]->token;
		exec->append_outfile = true;
	}
	else if (ft_strcmp(matrix[var->y]->token, "<<") == 0)
	{
		signal(SIGQUIT, SIG_IGN);
		exec->heredoc = true;
		handle_heredoc(matrix[++var->y]->token, "here_doc");
		exec->infile = "here_doc";
	}
}

static void	set_redirection_type(t_shell *exec, t_token **matrix, t_vars *var)
{
	int	x;

	x = 0;
	while (matrix[var->y])
	{
		if (matrix[var->y]->token_type == T_WORD)
			exec->cmd_args[x++] = matrix[var->y]->token;
		else if (matrix[var->y]->token_type == T_REDIR)
			handle_redirection(exec, matrix, var);
		if (matrix[var->y]->token_type == T_PIPE)
		{
			var->y++;
			break ;
		}
		var->y++;
	}
	exec->cmd_args[x] = NULL;
}

static t_shell	**init_exec(t_token **matrix, int count)
{
	t_shell	**exec;
	t_vars	var;

	exec = malloc(sizeof(t_shell *) * (count + 1));
	if (!exec)
		return (NULL);
	var.i = -1;
	var.y = 0;
	while (++var.i < count)
	{
		exec[var.i] = malloc(sizeof(t_shell));
		if (!exec[var.i])
			return (NULL);
		exec[var.i]->cmd_args = malloc(sizeof(char *) * 50);
		if (!exec[var.i]->cmd_args)
			return (NULL);
		ft_memset(exec[var.i]->cmd_args, 0, sizeof(char *) * 50);
		exec[var.i]->infile = NULL;
		exec[var.i]->outfile = NULL;
		exec[var.i]->append_outfile = false;
		exec[var.i]->heredoc = false;
		exec[var.i]->is_pipe = false;
		set_redirection_type(exec[var.i], matrix, &var);
	}
	return (exec[count] = NULL, exec);
}

static void	handle_execution_loop(t_shell **exec, t_vars *var, t_shell *data)
{
	while (++var->i < var->exec_limit)
	{
		if (exec_builting(exec, var, data))
			continue ;
		if (fork() == 0)
		{
			if (var->i > 0)
				dup2(var->pipe_fds[var->i - 1][0], STDIN_FILENO);
			if (var->i < var->exec_limit - 1)
				dup2(var->pipe_fds[var->i][1], STDOUT_FILENO);
			var->j = -1;
			while (++var->j < var->exec_limit - 1)
			{
				close(var->pipe_fds[var->j][0]);
				close(var->pipe_fds[var->j][1]);
			}
			execute(exec[var->i], data);
			exit(0);
		}
		else
		{
			wait(&data->status->exit_status);
			data->status->exit_status = WEXITSTATUS(data->status->exit_status);
		}
	}
}

int	main_execution(t_shell *data, t_token **matrix)
{
	t_vars	var;
	t_shell	**exec;

	var.exec_limit = execution_count(matrix);
	exec = init_exec(matrix, var.exec_limit);
	if (!exec)
		return (-1);
	var.i = -1;
	while (++var.i < var.exec_limit - 1)
		pipe(var.pipe_fds[var.i]);
	var.i = -1;
	handle_execution_loop(exec, &var, data);
	var.i = -1;
	while (++var.i < var.exec_limit - 1)
	{
		close(var.pipe_fds[var.i][0]);
		close(var.pipe_fds[var.i][1]);
	}
	var.i = -1;
	while (++var.i < var.exec_limit)
		wait(NULL);
	free_shell_matrix(exec);
	return (0);
}
