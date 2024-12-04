/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_input.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 11:14:42 by fmalungo          #+#    #+#             */
/*   Updated: 2024/12/04 11:14:45 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	creat_token(t_token **lst, char *str, int id, t_token_type token_type)
{
	t_token	*new;
	t_token	*tmp;

	new = (t_token *)malloc(sizeof(t_token) * 1);
	if (!new)
		return ;
	new->id = id;
	new->token = str;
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

t_token	*convert_input_to_stack(char *str)
{
	int		i;
	int		y;
	int		quote_id;
	char	tmp[1024];
	t_token	*new_token;

	i = -1;
	y = 0;
	quote_id = 0;
	new_token = NULL;
	while (str[++i])
	{
		if (str[i] == 39 || str[i] == 34)
		{
			if (i > 0)
			{
				tmp[y] = 0;
				creat_token(&new_token, ft_strdup(tmp), -1, 0);
			}
			quote_id = str[i++];
			y = 0;
			while (str[i] && str[i] != quote_id)
				tmp[y++] = str[i++];
			tmp[y] = '\0';
			creat_token(&new_token, ft_strdup(tmp), quote_id, 0);
			y = 0;
		}
		else
			tmp[y++] = str[i];
	}
	tmp[y] = 0;
	if (y > 0)
		creat_token(&new_token, ft_strdup(tmp), -1, 0);
	return (new_token);
}
