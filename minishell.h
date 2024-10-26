/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/09 12:38:14 by fmalungo          #+#    #+#             */
/*   Updated: 2024/10/09 13:16:49 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "./libft/libft.h"
# include <readline/history.h>
# include <readline/readline.h>
# include <sys/wait.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# define RED "\033[0;31m"
# define GREEN "\033[0;32m"
# define YELLOW "\033[0;33m"
# define BLUE "\033[3;34m"
# define PURPLE "\033[0;35m"
# define CYAN "\033[0;36m"
# define RESET "\033[0m"

typedef struct s_command
{
	/* data */
}						t_command;

typedef struct s_shell
{
	char				*cmd_input;
	char				*cur_dir;
	char				*username;
	char				*exec_path;
	char				**envp;
	char				**cmd_args;
	pid_t				new_process;
	struct sigaction	sa;

}						t_shell;

void					get_commands(t_shell *data);
void					input_handler(t_shell *data);
void					print_history(void);

#endif
