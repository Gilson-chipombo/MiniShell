/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 15:42:47 by gbravo-f          #+#    #+#             */
/*   Updated: 2024/11/15 15:42:50 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	here_document(t_shell *data)
{
	char	*input;
	char	*array[MAX_LENGTH];
	int		count;
	int		i;

	count = 0;
	while (1)
	{
		input = readline("> ");
		if (ft_strcmp(input, data->filename) == 0)
			break ;
		array[count++] = input;
	}
	i = -1;
	if (ft_strcmp(data->cmd_args[0], "cat") == 0 || ft_strcmp(data->cmd_args[0],
			"ssh") == 0)
	{
		while (++i < count)
			printf("%s\n", array[i]);
	}
	else
		return ;
	free(input);
	exit(1);
}

void	output_redirect(t_shell *data)
{
	int	i;
	int	fd;

	i = -1;
	data->aux = ft_split(data->cmd_input, '>');
	while (data->aux[++i])
		;
	data->cmd_args = ft_split2(data->aux[0]);
	data->filename = ft_strtrim(data->aux[i - 1], " ");
	if (*(ft_strchr(data->cmd_input, '>') + 1) == '>')
		fd = open(data->filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
	else
		fd = open(data->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
	{
		perror("bash");
		return ;
	}
	dup2(fd, STDOUT_FILENO);
	if (close(fd) == -1)
		perror("Error closing file descriptor");
}

void	input_redirect(t_shell *data)
{
	int	i;
	int	fd;

	i = -1;
	data->aux = ft_split(data->cmd_input, '<');
	while (data->aux[++i])
		;
	data->cmd_args = ft_split2(data->aux[0]);
	data->filename = ft_strtrim(data->aux[i - 1], " ");
	if (*(ft_strchr(data->cmd_input, '<') + 1) == '<')
		here_document(data);
	else
	{
		fd = open(data->filename, O_RDONLY);
		if (fd < 0)
		{
			perror("bash");
			return ;
		}
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
}
