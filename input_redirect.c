/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_redirect.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/11 17:33:44 by gbravo-f          #+#    #+#             */
/*   Updated: 2024/11/11 17:33:47 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void simple_input_redirect(t_shell *data)
{
    // int i;
    // int fd;
    // char    *cmd;

    // i = -1;
    data->cmd_args = ft_split2(data->aux[0]);
    // while (comand[++i] != NULL)
    // {
    //     if (strcmp(comand[i], "<") == 0)
    //     {
    //         if (comand[i + 1] == NULL)
    //         {
    //             printf("bash: syntax error near unexpected token \'newline\'");
    //             return ;
    //         }
    //         cmd = get_comand_before_redirect(comand, "<");
    //         fd = open(comand[i + 1], O_RDONLY);
    //         if (fd < 0)
    //         {
    //             printf("No such file or directory\n");
    //             return ;
    //         }
    //         dup2(fd, STDIN_FILENO);
    //         close(fd);
    //         comand[i] = NULL;
    //         break;
    //     } 
    // }
    // ft_execve(comand, cmd);   
}
