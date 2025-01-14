/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/07 15:37:36 by fmalungo          #+#    #+#             */
/*   Updated: 2024/12/07 15:37:43 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_var_value(t_shell *data, int *x)
{
	extern char	**environ;
	char		*var;
	int			i;
	int			e;

	i = 0;
	var = data->cmd_input + ((*x) + 1);
	if (ft_strncmp(var, "?", 1) == 0)
		return ((*x += 1), ft_itoa(data->status->exit_status));
	while (!(var[i] >= 32 && var[i] <= 37) && !(var[i] >= 9 && var[i] <= 13)
		&& !(var[i] >= 42 && var[i] <= 47) && var[i] != '\'' && var[i] != ':'
		&& var[i] != 61 && var[i] != 63 && var[i] != 64 && var[i] != 126
		&& var[i] != 94 && var[i] != '\0')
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

char	*get_token(char *str)
{
	t_vars	var;

	ft_memset(&var, 0, sizeof(t_vars));
	if (str[0] == '"')
		return (ft_strtrim(str, "\""));
	return (ft_strdup(str));
}

void	add_token(t_token **lst, char *str, int id, t_token_type token_type)
{
	t_token	*new;
	t_token	*tmp;

	new = (t_token *)malloc(sizeof(t_token) * 1);
	if (!new)
		return ;
	new->id = id;
	new->token = get_token(str);
	new->token_type = token_type;
	new->node = NULL;
	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	tmp = *lst;
	while (tmp->node)
		tmp = tmp->node;
	tmp->node = new;
}

void	process_token(t_shell *data, t_token **head, t_vars *var)
{
	var->y = T_WORD;
	if (data->tmp[var->i][0] == '\'' || data->tmp[var->i][0] == '"')
		var->quote_id = data->tmp[var->i][0];
	if (ft_strncmp(data->tmp[var->i], ">", 2) == 0
		|| ft_strncmp(data->tmp[var->i], ">>", 3) == 0
		|| ft_strncmp(data->tmp[var->i], "<", 2) == 0
		|| ft_strncmp(data->tmp[var->i], "<<", 3) == 0)
		var->y = T_REDIR;
	else if (ft_strncmp(data->tmp[var->i], "|", 2) == 0)
		var->y = T_PIPE;
	add_token(head, data->tmp[var->i], var->quote_id, var->y);
}

t_token	*tokenization(t_shell *data)
{
	t_token	*head;
	t_vars	var;

	var.i = -1;
	var.y = 0;
	head = NULL;
	data->tmp = NULL;
	var.quote_id = 0;
	handle_input(data);
	if (!data->tmp)
		return (NULL);
	while (data->tmp[++var.i])
		process_token(data, &head, &var);
	return (head);
}
