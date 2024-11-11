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

void    ft_execve(char **comand, char *cmd)
{
    int x;
    extern char **environ;
    t_shell data;

    data.envp = environ;
    data.exec_path = add_char_into_matrix(ft_split(getenv("PATH"),
						':'), cmd);
			x = -1;
			while (data.exec_path[++x])
				execve(data.exec_path[x], comand, environ);
}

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

void    simple_output_redirect(char **comand)
{
    int i;
    int fd;
    char *cmd;

    i = -1;
    while (comand[++i] != NULL)
    {
        if (strcmp(comand[i], ">") == 0)
        {
            printf("entrei\n");
            if (comand[i + 1] == NULL)
            {
               printf("bash: syntax error near unexpected token \'newline\'");
               return ; 
            }
            cmd = get_comand_before_redirect(comand, ">");
            fd = open(comand[i + i], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0)
                printf("zsh: no such file or directory: %s", comand[i + 1]);
            dup2(fd, STDOUT_FILENO);
            close(fd);
            comand[i] = NULL;
            break;
        }
    }
    ft_execve(comand, cmd);
    //if (execvp(cmd, comand) == -1)
      //  perror("Erro ao executar o comando");
}

void    double_output_redirect(char **comand)
{
    int i;
    int fd;
    char *cmd;

    i = -1;
    while (comand[++i] != NULL)
    {
        if (strcmp(comand[i], ">>") == 0)
        {
            if (comand[i + 1] == NULL)
            {
                printf("bash: syntax error near unexpected token \'newline\'");
                return ;
            }
            cmd = get_comand_before_redirect(comand, ">>");
            fd = open(comand[i + i], O_WRONLY | O_CREAT | O_APPEND, 0644);
            if (fd < 0)
                printf("zsh: no such file or directory: %s", comand[i + 1]);
            dup2(fd, STDOUT_FILENO);
            close(fd);
            comand[i] = NULL;
            break;
        }
    }
    ft_execve(comand, cmd);
}

int    check_redirection(char **comand)
{
    int i;

    i = -1;
    while (comand[++i] != NULL)
    {
        if (strcmp(comand[i], ">") == 0)
            simple_output_redirect(comand);
        else if (strcmp(comand[i], ">>") == 0)
            double_output_redirect(comand);
        else if (strcmp(comand[i], "<"))
            return (0);
        else if (strcmp(comand[i], "<<") == 0)
            return (0);
        else if (strcmp(comand[i], "&>") ==0 || strcmp(comand[i], "2>") == 0)
            return (0);
    }
    return (0);
}