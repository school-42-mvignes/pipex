# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/03 11:50:58 by vignesmatth       #+#    #+#              #
#    Updated: 2026/01/12 14:00:56 by mvignes          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRCS		= child_bonus.c\
			child_mid_bonus.c\
			create_bonus.c\
			file_main_bonus.c\
			utils_bonus.c\
			here_doc_bonus.c\
			path_and_exec_bonus.c\
			../get_next_line_pipex/get_next_line.c\
			../get_next_line_pipex/get_next_line_utils.c\


NAME   		= pipex_bonus.a
INCLUDES	= -I. -I.. -I../libft
CC          = gcc
CFLAGS      = -Wall -Wextra -Werror -g

RM			= rm -f
OBJS	  	= $(SRCS:.c=.o)

%.o: %.c pipex_bonus.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJS) pipex_bonus.h
	ar rcs $(NAME) $(OBJS)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re bonus