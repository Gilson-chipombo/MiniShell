/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   terminal_input_hanler.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/21 10:20:22 by fmalungo          #+#    #+#             */
/*   Updated: 2024/10/21 10:20:27 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**add_char_into_matrix(char **matrix, char *s)
{
	char	**new_matrix;
	int		y;
	size_t	x;

	y = 0;
	while (matrix[y])
		y++;
	new_matrix = (char **)malloc(sizeof(char *) * (y + 1));
	if (NULL == new_matrix)
		return (NULL);
	y = -1;
	while (matrix[++y])
	{
		x = ft_strlen(matrix[y]) + ft_strlen(s) + 2;
		new_matrix[y] = (char *)malloc(sizeof(char) * x);
		if (NULL == new_matrix[y])
			return (NULL);
		ft_strlcpy(new_matrix[y], matrix[y], ft_strlen(matrix[y]) + 1);
		ft_strlcat(new_matrix[y], "/", x);
		ft_strlcat(new_matrix[y], s, x);
	}
	new_matrix[y] = NULL;
	free_matrix(matrix);
	return (new_matrix);
}

void	redirection_verify(t_shell *data)
{
	// if (*(ft_strchr(data->cmd_input, '>') - 1) == '2'
	// 	|| (ft_strchr(data->cmd_input, '>') - 1) == '&')
	// 	return ;
	if (ft_strchr(data->cmd_input, '>') != NULL)
	{
		data->aux = ft_split(data->cmd_input, '>');
		if (*(ft_strchr(data->cmd_input, '>') + 1) == '>')
			double_output_redirect(data->aux);
		else
			simple_output_redirect(data);
	}
	else
	{
		// data->aux = ft_split(data->cmd_input, '<');
		// if (*(ft_strchr(data->cmd_input, '<') + 1) == '<')
		// 	double_output_redirect(data->cmd_input);
		// else
		// 	simple_input_redirect(data);
	}
	free_matrix(data->aux);
}

void	input_handler(t_shell *data)
{
	if ((ft_strchr(data->cmd_input, '>') != NULL) || (ft_strchr(data->cmd_input,
				'<') != NULL))
	{
		redirection_verify(data);
	}
	else if (ft_strchr(data->cmd_input, '|') != NULL)
		printf("pipe included\n");
	else
	{
		data->cmd_args = ft_split2(data->cmd_input);
		parser(data);
	}
}
