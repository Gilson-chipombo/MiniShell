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

char	*find_command_path(const char *command)
{
	t_vars		var;
	static char	full_path[MAX_BUF];

	var.path_env = getenv("PATH");
	if (!var.path_env)
		return (NULL);
	var.path = ft_strdup(var.path_env);
	var.dir = ft_strtok(var.path, ":");
	while (var.dir)
	{
		full_path[0] = '\0';
		ft_strcpy(full_path, var.dir);
		ft_strcat(full_path, "/");
		ft_strcat(full_path, command);
		var.fd = open(full_path, O_RDONLY);
		if (var.fd != -1)
		{
			close(var.fd);
			free(var.path);
			return (full_path);
		}
		var.dir = ft_strtok(NULL, ":");
	}
	free(var.path);
	return (NULL);
}

void	parse_arguments(char *command, t_command *cmd)
{
	cmd->var.tok = ft_split2(command);
	cmd->args = malloc(MAX_BUF * sizeof(char *));
	cmd->redirects.input_file = NULL;
	cmd->redirects.output_file = NULL;
	cmd->redirects.append_output = 0;
	cmd->var.i = -1;
	while (cmd->var.tok[++cmd->var.i] != NULL)
	{
		if (ft_strcmp(cmd->var.tok[cmd->var.i], "<") == 0)
			cmd->redirects.input_file = ft_strdup(cmd->var.tok[++cmd->var.i]);
		else if (ft_strcmp(cmd->var.tok[cmd->var.i], ">") == 0)
		{
			cmd->redirects.output_file = ft_strdup(cmd->var.tok[++cmd->var.i]);
			cmd->redirects.append_output = 0;
		}
		else if (ft_strcmp(cmd->var.tok[cmd->var.i], ">>") == 0)
		{
			cmd->redirects.output_file = ft_strdup(cmd->var.tok[++cmd->var.i]);
			cmd->redirects.append_output = 1;
		}
		else
			cmd->args[cmd->var.i] = cmd->var.tok[cmd->var.i];
	}
	cmd->args[cmd->var.i] = NULL;
	free(cmd->var.tok);
}

void	read_and_parse_input(t_Shell *shell, t_shell *data)
{
	shell->input = data->cmd_input;
	shell->input[ft_strcspn(shell->input, "\n")] = 0;
	shell->cmds = ft_split(shell->input, '|');
	shell->num_commands = 0;
	while (shell->cmds[shell->num_commands])
		shell->num_commands++;
	shell->num_pipes = shell->num_commands - 1;
}

void	execute_commands(t_Shell *shell, t_vars *var)
{
	t_command	*cmd;

	var->i = -1;
	while (++var->i < shell->num_pipes)
		pipe(shell->pipe_fds[var->i]);
	var->i = -1;
	while (++var->i < shell->num_commands)
	{
		shell->pid = fork();
		if (shell->pid == 0)
		{
			cmd = &shell->command_info[var->i];
			cmd->command = shell->cmds[var->i];
			parse_arguments(shell->cmds[var->i], cmd);
			setup_input_redirection(cmd, var->i, shell);
			setup_output_redirection(cmd, var->i, shell);
			var->j = -1;
			while (++var->j < shell->num_pipes)
			{
				close(shell->pipe_fds[var->j][0]);
				close(shell->pipe_fds[var->j][1]);
			}
			execve(find_command_path(cmd->args[0]), cmd->args, NULL);
		}
	}
}

void	pipe_handler(t_shell *data)
{
	t_Shell	shell;
	t_vars	vars;

	shell.input = malloc(MAX_BUF * sizeof(char));
	read_and_parse_input(&shell, data);
	execute_commands(&shell, &vars);
	cleanup_and_wait(&shell);
	free(shell.input);
	return ;
}
