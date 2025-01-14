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
# define MAX_LENGTH 7000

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
# define MAX_BUF 1024
# define MAX_CMDS 100

# define T_REDIR_INPUT 1
# define T_REDIR_OUTPUT 2
# define T_REDIR_APPEND 3

typedef enum e_token_type
{
	T_WORD = 1,
	T_REDIR,
	T_REDIR_IN,
	T_REDIR_OUT,
	T_REDIR_OUT_APP,
	T_PIPE,
}					t_token_type;

typedef struct s_status
{
	int				exit_status;
}					t_status;

typedef struct s_shell
{
	char			*cmd_input;
	char			*username;
	char			*echo_args;
	char			*filename;
	char			*delimiter;
	char			*infile;
	bool			append_outfile;
	bool			heredoc;
	char			*outfile;
	char			**exec_path;
	char			**envp;
	char			**cmd_args;
	char			**aux;
	char			**tmp;
	char			**process;
	int				pid;
	int				redir_type;
	pid_t			new_process;
	bool			is_redirect;
	bool			is_pipe;
	t_status		*status;
}					t_shell;

typedef struct s_token
{
	int				id;
	char			*token;
	t_token_type	token_type;
	struct s_token	*node;
}					t_token;

typedef struct s_redirects
{
	char			*input_file;
	char			*output_file;
	int				append_output;
}					t_redirects;

typedef struct s_vars
{
	int				i;
	int				x;
	int				y;
	int				j;
	int				fd;
	int				pipe_fds[100][2];
	int				exec_limit;
	int				quote_id;
	char			tmp[MAX_BUF];
	char			*path_env;
	char			*path;
	char			*dir;
	char			**tok;
	char			*name;
	char			*value;
	char			*equal_sign_pos;
	int				in_fd;
	int				out_fd;
	char			temp[1024];
	int				index;
	bool			in_quotes;
	char			quote_char;
}					t_vars;

typedef struct s_command
{
	char			*command;
	char			**args;
	t_redirects		redirects;
	t_vars			var;
}					t_command;

typedef struct s_Shell
{
	char			*input;
	char			**cmds;
	int				num_commands;
	pid_t			pid;
	char			*args[MAX_BUF];
	int				num_pipes;
	int				pipe_fds[MAX_CMDS][2];
	t_command		command_info[MAX_CMDS];
}					t_Shell;

int					ft_is_empty(char *str);
int					args_count(char *str);
int					token_size(t_token *list);
int					syntax_checker(char *str);
int					check_alpha(char *name);
int					execution_count(t_token **matrix);
int					main_execution(t_shell *data, t_token **matrix);
int					exec_builting(t_shell **exec, t_vars *var, t_shell *data);
int					ft_strcmp(char *s1, char *s2);
bool				is_delimiter(char c);
void				free_matrix(char **data);
void				free_lst(t_token *lst);
void				print_history(void);
void				execute(t_shell *data, t_shell *main_data);
void				process_variable(t_shell *data, t_vars *var);
void				process_char(char c, char *temp, int *index);
void				add_character(t_shell *data, t_vars *var);
void				add_special_character(t_shell *data, t_vars *var);
void				free_shell_matrix(t_shell **data);
t_token				*tokenization(t_shell *data);
void				exit_feat(t_shell *data, int exit_flag);
char				**split_token(char *s);
void				ft_exit(t_shell *data);
char				**add_char_into_matrix(char **matrix, char *s);
char				*ft_strncpy(char *dest, char *src, unsigned int n);
char				*ft_strndup(char *str, size_t n);
char				*ft_strcpy(char *dest, char *src);
char				*get_var_value(t_shell *data, int *x);
void				ft_export(t_shell *data);
void				ft_unset(char **cmd_args);
void				ft_sort(int argc, char *argv[]);
void				handle_input(t_shell *data);
void				redirection(t_shell *data);
void				show_export(t_shell *data);
void				sigint_handler(int signum);
void				sigQuit_handler(int signum);
void				handle_heredoc(const char *delimiter, const char *filename);

#endif
