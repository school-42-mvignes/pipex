/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 11:53:34 by vignesmatth       #+#    #+#             */
/*   Updated: 2026/01/05 19:27:43 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include "libft/libft.h"
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/wait.h>
# include <unistd.h>

typedef struct s_cmd
{
	char	*cmd;
	t_list	*param;
	t_cmd	*next;
}			t_cmd;

typedef struct s_pipex
{
	char	*file1;
	t_cmd	*cmd;
	char	*file2;
}			t_pipex;

/**********#=====FILE_MAIN.C=====#**********/
int			main(int ac, char *av[]);
t_pipex		init_pipex(t_pipex **pipex, char *av[], int ac);
void		init_cmd(t_cmd **cmd, char *av[], int size);
int			init_param(t_list **param, char *av);
t_cmd		*ft_cmdnew(char *content);
int			size_cmd(char *av[], int ac);

#endif