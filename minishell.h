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
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/wait.h>
# include <unistd.h>

# define RED "\033[0;31m"
# define GREEN "\033[0;32m"
# define YELLOW "\033[0;33m"
# define BLUE "\033[3;34m"
# define PURPLE "\033[0;35m"
# define CYAN "\033[0;36m"
# define RESET "\033[0m"
# define S_QUOTE 1
# define D_QUOTE 0

typedef enum e_token_type
{
	T_CMD = 1,
	T_ARG,
	T_REDIR,
	T_PIPE,

}						t_token_type;

typedef struct s_shell
{
	char				*cmd_input;
	char				*username;
	char				*echo_args;
	char				*filename;
	char				**exec_path;
	char				**envp;
	char				**cmd_args;
	char				**aux;
	char				**process;
	pid_t				new_process;
	bool				is_redirect;
	struct sigaction	sa;

}						t_shell;

typedef struct s_token
{
	int					id;
	char				*token;
	t_token_type		token_type;
	struct s_token		*node;
}						t_token;

void					get_commands(t_shell *data);
void					input_handler(t_shell *data);
void					parser(t_shell *data);
void					free_matrix(char **data);
char					*echo_quote_checker(char *str);
char					**ft_split2(char const *s);
char					*get_comand_before_redirect(char **comand,
							char *signal);
char					**add_char_into_matrix(char **matrix, char *s);
void					print_history(void);
void					ft_export(char **comand);
void					ft_unset(char **comand);
void					sh_env(void);
void					show_export(void);
void					ft_sort(int argc, char *argv[]);
void					ft_strcat(char *dest, const char *src);
// void					ft_execve(t_shell *data);
void					redirection_verify(t_shell *data);
int						check_redirection(char **comand);
void					simple_input_redirect(t_shell *data);
void					output_redirect(t_shell *data);
void					input_redirect(t_shell *data);
// void					double_input_redirect(char **comand);
void					exit_feat(t_shell *data, int exit_flag);
void					echo_feat(t_shell *data);
void					lexical_analysis(t_shell *data);
void					free_lst(t_token *lst);
int						args_count(t_shell *data);
t_token					*convert_input_to_stack(char *str);

#endif
