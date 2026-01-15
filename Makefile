# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/03 11:38:26 by vignesmatth       #+#    #+#              #
#    Updated: 2026/01/15 18:14:55 by mvignes          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME		= pipex
NAME_BONUS	= pipex_bonus
INC			= pipex.h
CC			= gcc
CFLAGS		= -Wall -Wextra -Werror -g
INCLUDES	= -Ilibft -Isrcs

#=====Libft=====#
LIBFT_DIR	= libft
LIBFT_LIB	= $(LIBFT_DIR)/libft.a

#=====Mandatory pipex=====#
MANDATORY_DIR	= Mandatory
MANDATORY_LIB	= $(MANDATORY_DIR)/mandatory.a

#=====Bonus pipex=====#
BONUS_DIR	= Bonus
BONUS_LIB	= $(BONUS_DIR)/pipex_bonus.a

all: $(LIBFT_LIB) $(MANDATORY_LIB) $(NAME)


$(NAME): $(LIBFT_LIB) $(MANDATORY_LIB)
	$(CC) $(CFLAGS) $(MANDATORY_LIB) $(LIBFT_LIB) -o $(NAME)
	@printf "\e[1;32m\n"
	@printf " ______ _____ ______ _______ _    _  \n"
	@printf "(_____ (_____|_____ (_______) \  / / \n"
	@printf " _____) ) _   _____) )____   \ \/ /  \n"
	@printf "|  ____/ | | |  ____/  ___)   )  (   \n"
	@printf "| |     _| |_| |    | |_____ / /\ \  \n"
	@printf "|_|    (_____)_|    |_______)_/  \_\ \n"
	@printf "\n"
	@printf " _ __ _____   _(_) __ _ _ ___  ___  ___  \n"
	@printf "| '_ ' _ \ \ / / |/ _  |  _  \/ _ \/ __| \n"
	@printf "| | | | | \ V /| | (_| | | | |  __/\__ \ \n"
	@printf "|_| |_| |_|\_/ |_|\__, |_| |_|\___||___/ \n"
	@printf "                  |___/                  \n"
	@printf "\e[0m\n"
	@echo "Compilation terminée !"


bonus: $(LIBFT_LIB) $(BONUS_LIB)
	$(CC) $(CFLAGS) $(BONUS_LIB) $(LIBFT_LIB) -o $(NAME)
	@printf "\e[1;32m\n"
	@printf " ______ _____ ______ _______ _    _  \n"
	@printf "(_____ (_____|_____ (_______) \  / / \n"
	@printf " _____) ) _   _____) )____   \ \/ /  \n"
	@printf "|  ____/ | | |  ____/  ___)   )  (   \n"
	@printf "| |     _| |_| |    | |_____ / /\ \  \n"
	@printf "|_|    (_____)_|    |_______)_/  \_\ \n"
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

$(MANDATORY_LIB):
	@make -C $(MANDATORY_DIR)

$(BONUS_LIB):
	@make -C $(BONUS_DIR)

clean:
	@make clean -C $(LIBFT_DIR)
	@make clean -C $(MANDATORY_DIR)
	@make clean -C $(BONUS_DIR)

fclean: clean
	rm -f $(NAME)
	@make fclean -C $(LIBFT_DIR)
	@make fclean -C $(MANDATORY_DIR)
	@make fclean -C $(BONUS_DIR)

re: fclean all

.PHONY: all clean fclean re bonus
