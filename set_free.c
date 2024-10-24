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

void	free_matrix(char **data)
{
	int	i;

	if (data == NULL)
		return ;
	i = 0;
	while (data[i])
        free(data[i++]);
    free(data);
}
