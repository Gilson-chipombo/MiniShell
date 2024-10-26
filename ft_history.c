/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_history.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/26 11:27:35 by gbravo-f          #+#    #+#             */
/*   Updated: 2024/10/26 11:27:38 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_history(void)
{
	int			i;
	HIST_ENTRY	**history;

	i = -1;
	history = history_list();
	if (history)
	{
		while (history[++i])
			printf("%d %s\n", i + history_base, history[i]->line);
	}
}
