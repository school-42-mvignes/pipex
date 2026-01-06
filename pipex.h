/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 11:53:34 by vignesmatth       #+#    #+#             */
/*   Updated: 2026/01/06 11:02:42 by mvignes          ###   ########.fr       */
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
	char			**args;
	int				pos;
	struct s_cmd	*next;
}					t_cmd;

typedef struct s_pipex
{
	char			*file1;
	t_cmd			*cmd;
	int				size;
	char			*file2;
}					t_pipex;

/**********#=====FILE_MAIN.C=====#**********/
int			main(int ac, char *av[], char **envp);

#endif