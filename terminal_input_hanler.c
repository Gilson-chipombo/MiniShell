/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   terminal_input_hanler.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/21 10:20:22 by fmalungo          #+#    #+#             */
/*   Updated: 2024/10/21 10:20:27 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void    input_handler(t_shell *data)
{
    if (ft_strchr(data->cmd_input, '|') != NULL)
        printf("pipe included\n");
    else
    {
        data->cmd_args = ft_split(data->cmd_input, ' ');
    }
}
