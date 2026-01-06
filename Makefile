# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: vignesmattheu <vignesmattheu@student.42    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/03 11:38:26 by vignesmatth       #+#    #+#              #
#    Updated: 2026/01/05 22:40:58 by vignesmatth      ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME        = pipex
INC			= pipex.h
CC          = gcc
CFLAGS      = -Wall -Wextra -Werror -g
INCLUDES    = -Ilibft -Isrcs

#=====Libft=====#
LIBFT_DIR   = libft
LIBFT_LIB   = $(LIBFT_DIR)/libft.a

#=====Code pipex=====#
SRCS_DIR   = srcs
SRCS_LIB   = $(SRCS_DIR)/srcs.a


all: $(LIBFT_LIB) $(SRCS_LIB) $(NAME)

$(NAME): $(LIBFT_LIB) $(SRCS_LIB)
	$(CC) $(CFLAGS) $(SRCS_LIB) $(LIBFT_LIB) -o $(NAME)
	@printf "\e[1;32m\n"
	@printf " ______ _____ ______ _______ _    _ \n"
	@printf "(_____ (_____|_____ (_______) \  / /\n"
	@printf " _____) ) _   _____) )____   \ \/ / \n"
	@printf "|  ____/ | | |  ____/  ___)   )  (  \n"
	@printf "| |     _| |_| |    | |_____ / /\ \ \n"
	@printf "|_|    (_____)_|    |_______)_/  \_\\n"
	@printf "\n"
	@printf " _ __ _____   _(_) __ _ _ ___  ___  ___  \n"
	@printf "| '_ ' _ \ \ / / |/ _  |  _  \/ _ \/ __| \n"
	@printf "| | | | | \ V /| | (_| | | | |  __/\__ \ \n"
	@printf "|_| |_| |_|\_/ |_|\__, |_| |_|\___||___/ \n"
	@printf "                  |___/                  \n"
	@printf "\e[0m\n"
	@echo "Compilation terminée !"


$(LIBFT_LIB):
	@make -C $(LIBFT_DIR)
	@make bonus -C $(LIBFT_DIR)

$(SRCS_LIB):
	@make -C $(SRCS_DIR)

clean:
	@make clean -C $(LIBFT_DIR)
	@make clean -C $(SRCS_DIR)

fclean: clean
	rm -f $(NAME)
	@make fclean -C $(LIBFT_DIR)
	@make fclean -C $(SRCS_DIR)

re: fclean all

.PHONY: all clean fclean re test valgrind
