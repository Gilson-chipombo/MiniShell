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

void    right_redirect(char **comand)
{
    int i;
    int fd;

    i = -1;
    while (comand[++i] != NULL)
    {
        if (strcmp(comand[i], ">") == 0)
        {
            if (comand[i + 1] == NULL)
            {
               printf("bash: syntax error near unexpected token \'newline\'");
               return ; 
            }
            fd = open(comand[i + i], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0)
                printf("zsh: no such file or directory: %s", comand[i + 1]);
            dup2(fd, STDOUT_FILENO);
            close(fd);
            comand[i] = NULL;
            break;
        }
    }
    if (execvp(comand[0], comand) == -1)
        perror("Erro ao executar o comando");
}

void    left_redirect()
{
    return ;
}

int    check_redirection(char **comand)
{
    int i;

    i = -1;
    while (comand[++i] != NULL)
    {
        if (strcmp(comand[i], ">") == 0)
            right_redirect(comand);
        else if (strcmp(comand[i], "<") == 0)
            left_redirect(comand);
    }
    return (0);
}