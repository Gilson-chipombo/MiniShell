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

	ft_memset(&data, 0, sizeof(t_shell));
	data.cur_dir = getcwd(NULL, 0);
	data.username = getenv("USER");
	while (1)
	{
		if (NULL != data.username)
			printf(BLUE "%s" RESET, data.username);
		else
			printf(BLUE "minishell %s" RESET, data.cur_dir);
		data.cmd_input = readline("> ");
		get_commands(data.cmd_input);
	}
	return (0);
}
