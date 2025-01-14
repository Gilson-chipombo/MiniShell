/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 15:21:32 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/01/13 15:21:34 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_alpha(char *name)
{
	if (name[0] == '=' || !ft_isalpha(name[0]))
	{
		printf("export: '%s': not a valid identifier\n", name);
		return (1);
	}
	return (0);
}
