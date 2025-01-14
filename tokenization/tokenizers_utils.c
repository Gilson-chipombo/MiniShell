/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizers_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 01:14:46 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/01/14 01:14:48 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	process_char(char c, char *temp, int *index)
{
	temp[*index] = c;
	(*index)++;
}

bool	is_delimiter(char c)
{
	return (c == ' ');
}
