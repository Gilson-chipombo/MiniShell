/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/10 14:21:58 by gbravo-f          #+#    #+#             */
/*   Updated: 2024/11/10 14:22:01 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// void    ft_execve(char **cmd)
// {
//     int x;
//     extern char **environ;
//     t_shell data;
    
//     data.envp = environ;
//     data.exec_path = add_char_into_matrix(ft_split(getenv("PATH"),
// 						':'), cmd);
// 			x = -1;
// 			while (data.exec_path[++x])
// 				execve(data.exec_path[x], cmd, environ);
// }

char *get_comand_before_redirect(char **comand, char *signal)
{
    int len = 0;
    int i;

    i = -1;
    while (comand[++i] != NULL)
    {
        if (strcmp(comand[i], signal) == 0)
            break;
        len += ft_strlen(comand[i]) + 1;
    }
    char *result = (char *)malloc(len + 1);
    result[0] = '\0';
    int  j;
    j = -1;
    while (++j < i)
    {
        ft_strcat(result, comand[j]);
        if (j < i - 1)
            ft_strcat(result, " ");
    }
    return result;
}

// int    check_redirection(char **comand)
// {
//     int i;

//     i = -1;
//     while (comand[++i] != NULL)
//     {
//         if (strcmp(comand[i], ">") == 0)
//             simple_output_redirect(comand);
//         else if (strcmp(comand[i], ">>") == 0)
//             double_output_redirect(comand);
//         else if (strcmp(comand[i], "<"))
//             simple_input_redirect(comand);
//         else if (strcmp(comand[i], "<<") == 0)
//             return (0); //double_input_redirect(comand);
//         else if (strcmp(comand[i], "&>") ==0 || strcmp(comand[i], "2>") == 0)
//             return (0);
//     }
//     return (0);
// }