/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lx_analysis.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/25 11:41:50 by fmalungo          #+#    #+#             */
/*   Updated: 2024/11/25 11:41:56 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_var_value(char *var, int *x)
{
	extern char	**environ;
	int			i;
	int			e;

	i = 0;
	while ((var[i] != ' ' && !(var[i] >= 9 && var[i] <= 13)) && var[i] != ','
		&& var[i] != '.' && var[i] != '\'' && var[i] != '$' && var[i] != '\0')
		i++;
	*x += i;
	e = -1;
	while (environ[++e])
	{
		if (ft_strncmp(var, environ[e], i) == 0 && environ[e][i] == '=')
			return (ft_strchr(environ[e], '=') + 1);
	}
	return (NULL);
}

void	analyse_token(t_token *lst, t_shell *data)
{
	t_token	*tmp;
	char	aux[7000000];
	char	*strtmp;
	int		i;
	int		x;

	x = 0;
	tmp = lst;
	ft_memset(&aux, 0, sizeof(aux));
	while (tmp != NULL)
	{
		i = -1;
		while (tmp->token[++i] != 0)
		{
			if (tmp->token[i] == '$' && (tmp->id == '"' || tmp->id == -1))
			{
				strtmp = get_var_value(tmp->token + (i + 1), &i);
				while (strtmp != NULL && *strtmp != 0)
					aux[x++] = *strtmp++;
			}
			else
				aux[x++] = tmp->token[i];
		}
		tmp = tmp->node;
	}
	data->cmd_input = ft_strtrim(aux, " ");
}

void	lexical_analysis(t_shell *data)
{
	t_token	*lst;

	lst = NULL;
	lst = convert_input_to_stack(data->cmd_input);
	free(data->cmd_input);
	analyse_token(lst, data);
	free_lst(lst);
}
