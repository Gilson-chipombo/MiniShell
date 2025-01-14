/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/09 21:40:53 by fmalungo          #+#    #+#             */
/*   Updated: 2024/12/09 21:40:55 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	execution_count(t_token **matrix)
{
	int	count;
	int	i;

	i = 0;
	count = 1;
	if (matrix == NULL || *matrix == NULL)
		return (0);
	while (matrix[i] != NULL)
	{
		if (matrix[i]->token_type == T_PIPE)
			count++;
		i++;
	}
	return (count);
}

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
