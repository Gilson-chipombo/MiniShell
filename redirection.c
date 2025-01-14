/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 14:02:40 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/01/08 14:02:43 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_heredoc(const char *delimiter, const char *filename)
{
	char	*line;
	size_t	len;
	ssize_t	nread;
	int		fd;

	line = NULL;
	len = 0;
	fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		perror("Erro ao criar arquivo para heredoc");
		exit(1);
	}
	while (1)
	{
		nread = getline(&line, &len, stdin);
		if (nread == -1)
			break ;
		if (ft_strncmp(line, delimiter, strlen(delimiter)) == 0
			&& line[strlen(delimiter)] == '\n')
			break ;
		write(fd, line, nread);
	}
	free(line);
	close(fd);
}

void	input_redirection(t_shell *data, t_vars *var)
{
	if (data->heredoc)
	{
		var->in_fd = open(data->infile, O_RDONLY);
		if (var->in_fd < 0)
		{
			perror("Erro ao abrir arquivo de heredoc");
			exit(EXIT_FAILURE);
		}
		dup2(var->in_fd, STDIN_FILENO);
		close(var->in_fd);
	}
	else
	{
		var->in_fd = open(data->infile, O_RDONLY);
		if (var->in_fd < 0)
			exit(EXIT_FAILURE);
		dup2(var->in_fd, STDIN_FILENO);
		close(var->in_fd);
	}
}

void	redirection(t_shell *data)
{
	t_vars	var;

	var.in_fd = -1;
	var.out_fd = -1;
	if (data->infile)
		input_redirection(data, &var);
	if (data->outfile)
	{
		if (data->append_outfile)
			var.out_fd = open(data->outfile, O_WRONLY | O_CREAT | O_APPEND,
					0644);
		else
			var.out_fd = open(data->outfile, O_WRONLY | O_CREAT | O_TRUNC,
					0644);
		if (var.out_fd < 0)
			exit(EXIT_FAILURE);
		dup2(var.out_fd, STDOUT_FILENO);
		close(var.out_fd);
	}
}
