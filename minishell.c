/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/09 12:38:03 by fmalungo          #+#    #+#             */
/*   Updated: 2024/10/09 13:16:11 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(void)
{
	t_shell	data;

	memset(&data, 0, sizeof(t_shell));
	while (1)
	{
		printf(BLUE "minishell" RESET);
		data.cmd_input = readline("> ");
	}
	return (0);
}
