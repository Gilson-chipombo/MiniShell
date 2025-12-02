/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/07 11:21:19 by fmalungo          #+#    #+#             */
/*   Updated: 2024/12/07 11:21:21 by fmalungo         ###   ########.fr       */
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

void	ft_minishell(t_shell *data)
{
	t_token	*token_list;
	t_token	*tmp;
	t_token	**matrix;
	int		num_token;
	int		i;

	i = 0;
	if (*data->cmd_input != '\0')
		add_history(data->cmd_input);
	if (syntax_checker(data->cmd_input) == -1)
		return ;
	token_list = tokenization(data);
	tmp = token_list;
	num_token = token_size(token_list);
	matrix = (t_token **)malloc((num_token + 1) * sizeof(t_token *));
	while (token_list != NULL)
	{
		matrix[i++] = token_list;
		token_list = token_list->node;
	}
	matrix[i] = NULL;
	main_execution(data, matrix);
	free_lst(tmp);
	free_matrix(data->tmp);
	free(matrix);
}

int	main(void)
{
	t_shell		data;
	t_status	status;
	extern char	**environ;

	signal(SIGINT, sigint_handler);
	signal(SIGQUIT, SIG_IGN);
	status.exit_status = 0;
	while (1)
	{
		data.envp = environ;
		data.status = &status;
		data.username = prompt_name(getenv("USER"));
		data.cmd_input = readline(data.username);
		if (!data.cmd_input)
		{
			free(data.username);
			break ;
		}
		ft_putstr_fd("\001\033[0m\002", 1);
		ft_minishell(&data);
		free(data.username);
		free(data.cmd_input);
	}
	return (0);
}
