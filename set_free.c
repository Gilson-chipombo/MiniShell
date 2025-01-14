/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_free.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 16:39:27 by fmalungo          #+#    #+#             */
/*   Updated: 2024/10/23 16:39:32 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exit_feat(t_shell *data, int exit_flag)
{
	if (*data->username)
		free(data->username);
	if (data->cmd_args != NULL)
		free_matrix(data->cmd_args);
	if (data->exec_path != NULL)
		free_matrix(data->exec_path);
	if (data->is_pipe == false)
	{
		if (*data->cmd_input)
			free(data->cmd_input);
	}
	if (exit_flag == 1)
		exit(EXIT_SUCCESS);
}

void	free_matrix(char **data)
{
	int	i;

	if (data == NULL)
		return ;
	i = 0;
	while (data[i])
	{
		free(data[i]);
		data[i++] = NULL;
	}
	free(data);
	data = NULL;
}

void	free_shell_matrix(t_shell **data)
{
	int	i;

	if (data == NULL)
		return ;
	i = 0;
	while (data[i])
	{
		free(data[i]->cmd_args);
		free(data[i]);
		data[i++] = NULL;
	}
	free(data);
	data = NULL;
}

void	free_lst(t_token *lst)
{
	t_token	*tmp;

	while (lst != NULL)
	{
		tmp = lst;
		lst = lst->node;
		free(tmp->token);
		free(tmp);
	}
}
