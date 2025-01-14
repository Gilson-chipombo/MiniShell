/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/07 17:38:54 by gbravo-f          #+#    #+#             */
/*   Updated: 2024/12/07 17:46:40 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	add_token(char **tokens, int *token_count, char *temp)
{
	tokens[*token_count] = malloc(ft_strlen(temp) + 1);
	if (!tokens[*token_count])
		return ;
	ft_strcpy(tokens[*token_count], temp);
	(*token_count)++;
}

static void	add_temp_token(char **tokens, int *token_count, char *temp,
		int *index)
{
	temp[*index] = '\0';
	if (ft_strlen(temp) > 0)
		add_token(tokens, token_count, temp);
	*index = 0;
}

bool	check_quotes(const char *input, t_vars *var, char **tokens,
		int *token_count)
{
	if ((input[var->i] == '"' || input[var->i] == '\'') && !var->in_quotes)
	{
		var->in_quotes = true;
		var->quote_char = input[var->i];
		process_char(input[var->i], var->temp, &var->index);
		var->i++;
		return (true);
	}
	else if (input[var->i] == var->quote_char && var->in_quotes)
	{
		var->in_quotes = false;
		process_char(input[var->i], var->temp, &var->index);
		add_temp_token(tokens, token_count, var->temp, &var->index);
		var->i++;
		return (true);
	}
	return (false);
}

void	tokenize(const char *input, char **tokens, int *token_count)
{
	t_vars	var;

	var.index = 0;
	var.i = 0;
	var.in_quotes = false;
	var.quote_char = '\0';
	while (input[var.i])
	{
		if (check_quotes(input, &var, tokens, token_count))
			continue ;
		if (is_delimiter(input[var.i]) && !var.in_quotes)
		{
			if (var.index > 0)
				add_temp_token(tokens, token_count, var.temp, &var.index);
		}
		else
			process_char(input[var.i], var.temp, &var.index);
		var.i++;
	}
	if (var.index > 0)
		add_temp_token(tokens, token_count, var.temp, &var.index);
	tokens[*token_count] = NULL;
}

char	**split_token(char *input)
{
	char	**tokens;
	int		token_count;

	tokens = malloc(sizeof(char *) * 100);
	if (!tokens)
		return (NULL);
	token_count = 0;
	tokenize(input, tokens, &token_count);
	return (tokens);
}
