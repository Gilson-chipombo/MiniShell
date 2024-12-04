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

char	*prompt_name(char *str)
{
	char	*name;

	if (str == NULL)
		return (ft_strdup("MiniShell% "));
	name = malloc(sizeof(char) * 100);
	if (name == NULL)
		return (ft_strdup("MiniShell% "));
	ft_memset(name, 0, sizeof(char *));
	ft_strlcat(name, "\001\033[22;32;9m\002", 100);
	ft_strlcat(name, str, 100);
	ft_strlcat(name, "\001\033[0m\002% \001\033[0;33m\002", 100);
	return (name);
}

int	main(int ac, char *av[], char *envp[])
{
	t_shell	data;

	if (ac > 1 || av == NULL)
		return (0);
	while (1)
	{
		ft_memset(&data, 0, sizeof(t_shell));
		data.envp = envp;
		data.username = prompt_name(getenv("USER"));
		data.cmd_input = readline(data.username);
		ft_putstr_fd("\001\033[0m\002", 1);
		if (*data.cmd_input != '\0')
			add_history(data.cmd_input);
		get_commands(&data);
		exit_feat(&data, 0);
	}
	return (0);
}
