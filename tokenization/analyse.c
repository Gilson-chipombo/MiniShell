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

void	process_variable(t_shell *data, t_vars *var)
{
	char	*var_value;
	int		i;

	i = 0;
	var_value = get_var_value(data, &var->x);
	var->x++;
	while (var_value != NULL && var_value[i] != '\0')
		var->tmp[var->i++] = var_value[i++];
	if ('?' == *(data->cmd_input + var->x - 1))
	{
		free(var_value);
		var_value = NULL;
	}
}

void	add_character(t_shell *data, t_vars *var)
{
	var->tmp[var->i++] = data->cmd_input[var->x];
	var->x++;
}

void	process_character(t_shell *data, t_vars *var)
{
	if (data->cmd_input[var->x] == '>' || data->cmd_input[var->x] == '<'
		|| data->cmd_input[var->x] == '|')
	{
		var->tmp[var->i++] = ' ';
		var->tmp[var->i++] = data->cmd_input[var->x++];
		if (var->tmp[var->i - 1] == data->cmd_input[var->x])
			var->tmp[var->i++] = data->cmd_input[var->x++];
		var->tmp[var->i++] = ' ';
	}
	else if (data->cmd_input[var->x] == '$')
		process_variable(data, var);
	else
		add_character(data, var);
}

void	handle_quote(t_shell *data, t_vars *var)
{
	var->quote_id = data->cmd_input[var->x++];
	while (data->cmd_input[var->x] != var->quote_id
		&& data->cmd_input[var->x] != '\0')
	{
		if (data->cmd_input[var->x] == '$' && var->quote_id == '\"')
			process_variable(data, var);
		else if (data->cmd_input[var->x] == '>'
			|| data->cmd_input[var->x] == '<' || data->cmd_input[var->x] == '|')
		{
			var->tmp[var->i++] = '"';
			var->tmp[var->i++] = data->cmd_input[var->x++];
			while (var->tmp[var->i - 1] == data->cmd_input[var->x]
				&& data->cmd_input[var->x] != '\0')
				var->tmp[var->i++] = data->cmd_input[var->x++];
			var->tmp[var->i++] = '"';
		}
		else
			add_character(data, var);
	}
	if (data->cmd_input[var->x] == var->quote_id)
		var->x++;
}

void	handle_input(t_shell *data)
{
	t_vars	var;

	ft_memset(&var, 0, sizeof(t_vars));
	while (data->cmd_input[var.x] != '\0')
	{
		if (data->cmd_input[var.x] == '"' || data->cmd_input[var.x] == '\'')
			handle_quote(data, &var);
		else
			process_character(data, &var);
	}
	var.tmp[var.i] = '\0';
	data->tmp = split_token(var.tmp);
}
