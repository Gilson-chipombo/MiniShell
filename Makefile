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

SRC = minishell.c exec_cmd.c terminal_input_hanler.c set_free.c ft_split2.c \
		parser.c ft_history.c export.c echo.c sort_params.c ft_strcat.c unset.c \
		redirection.c \
		./parse/token_utils.c ./parse/handle_input.c ./parse/lx_analysis.c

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
