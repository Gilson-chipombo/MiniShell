/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output_redirect.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/11 18:44:11 by gbravo-f          #+#    #+#             */
/*   Updated: 2024/11/11 18:44:22 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

void	simple_output_redirect(t_shell *data)
{
	int	i;
	int	fd;

	i = -1;
	while (data->aux[++i])
		;
	data->cmd_args = ft_split2(data->aux[0]);
	fd = open(data->aux[i - 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
		perror("bash");
	dup2(fd, STDOUT_FILENO);
	if (close(fd) == -1)
		perror("Error closing file descriptor");
	else
		printf("File descriptor closed successfully\n");
}

void	double_output_redirect(char **comand)
{
	int	i;
	int	fd;

	// char	*cmd;
	i = -1;
	while (comand[++i] != NULL)
	{
		if (strcmp(comand[i], ">>") == 0)
		{
			if (comand[i + 1] == NULL)
			{
				printf("bash: syntax error near unexpected token \'newline\'");
				return ;
			}
			// cmd = get_comand_before_redirect(comand, ">>");
			fd = open(comand[i + i], O_WRONLY | O_CREAT | O_APPEND, 0644);
			if (fd < 0)
				printf("bash: no such file or directory: %s", comand[i + 1]);
			dup2(fd, STDOUT_FILENO);
			close(fd);
			comand[i] = NULL;
			break ;
		}
	}
	// ft_execve(comand, cmd);
}
