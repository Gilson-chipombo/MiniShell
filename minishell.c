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

int	main(int ac, char *av[], char *envp[])
{
	t_shell	data;

	if (ac > 1 || av == NULL)
		return (0);
	ft_memset(&data, 0, sizeof(t_shell));
	data.cur_dir = getcwd(NULL, 0);
	data.envp = envp;
	data.username = getenv("USER");
	while (1)
	{
		if (NULL != data.username)
			printf(BLUE "%s" RESET, data.username);
		else
			printf(BLUE "minishell %s" RESET, data.cur_dir);
		data.cmd_input = readline("> ");
		if(strcmp(data.cmd_input, "exit") == 0)
			break;
		if (strcmp(data.cmd_input, "history") == 0)
			print_history();
		else
		{
			if (data.cmd_input && *data.cmd_input)
				add_history(data.cmd_input);
			get_commands(&data);
		}
		char **word_export = ft_split(data.cmd_input, ' ');
		if (word_export[0] != NULL){
			//if (strcmp("export", word_export[0]) == 0)
				//ft_export(word_export);
			
		}
	}
	return (0);
}
