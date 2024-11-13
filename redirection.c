/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/10 14:21:58 by gbravo-f          #+#    #+#             */
/*   Updated: 2024/11/10 14:22:01 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
	fd = open(data->filename, O_RDONLY);
	if (fd < 0)
	{
		perror("bash");
		return ;
	}
	dup2(fd, STDIN_FILENO);
	close(fd);
}
