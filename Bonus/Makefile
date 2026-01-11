# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/03 11:50:58 by vignesmatth       #+#    #+#              #
#    Updated: 2026/01/11 18:53:30 by mvignes          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRCS		= child.c\
			child_mid.c\
			create.c\
			file_main.c\
			utils.c\
			path_and_exec.c\


NAME   		= bonus.a
INCLUDES	= -I. -I.. -I../libft
CC          = gcc
CFLAGS      = -Wall -Wextra -Werror -g

RM			= rm -f
OBJS	  	= $(SRCS:.c=.o)

%.o: %.c ../pipex.h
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