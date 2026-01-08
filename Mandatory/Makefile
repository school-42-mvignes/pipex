# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/03 11:50:58 by vignesmatth       #+#    #+#              #
#    Updated: 2026/01/11 18:43:32 by mvignes          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRCS		= child.c\
			create.c\
			file_main.c\
			utils.c\
			path_and_exec.c\


NAME   		= mandatory.a
INCLUDES	= -I. -I.. -I../libft
CC          = gcc
CFLAGS      = -Wall -Wextra -Werror -g

RM			= rm -f
OBJS	  	= $(SRCS:.c=.o)

%.o: %.c ../pipex.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJS) pipex.h
	ar rcs $(NAME) $(OBJS)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re bonus