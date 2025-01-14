# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/10/09 12:47:44 by fmalungo          #+#    #+#              #
#    Updated: 2024/10/09 13:09:16 by fmalungo         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell

CC = cc

CFLAGS = -Wall -Wextra -Werror

SRC = minishell.c export.c signals.c ft_strcmp.c ft_history.c ft_strndup.c ft_strncpy.c unset.c export_check.c \
		redirection.c sort_params.c set_free.c input_utils.c execute/exec_builtin.c execute/init_exec.c\
		tokenization/token_utils.c tokenization/tokenizer.c tokenization/token.c tokenization/analyse.c\
		execute/execute.c execute/execute_utils.c tokenization/tokenizers_utils.c ft_strcpy.c exit.c

OBJ = $(SRC:.c=.o)

LIBFT = ./libft/libft.a

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(LIBFT) $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) -lreadline -o $(NAME)

$(LIBFT):
	$(MAKE) -C ./libft

all: $(NAME)

clean:
	rm -f $(OBJ)
	$(MAKE) clean -C ./libft

fclean: clean
	rm -f $(NAME)
	$(MAKE) fclean -C ./libft

re: fclean all

.PHONY: all clean fclean re
