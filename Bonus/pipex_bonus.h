/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 11:53:34 by vignesmatth       #+#    #+#             */
/*   Updated: 2026/01/12 13:38:09 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_BONUS_H
# define PIPEX_BONUS_H

# include "../get_next_line_pipex/get_next_line.h"
# include "../libft/libft.h"
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/wait.h>
# include <unistd.h>

typedef struct s_cmd
{
	char			**args;
	struct s_cmd	*next;
}					t_cmd;

typedef struct s_pipex
{
	char			*infile;
	int				infile_fd;
	char			*outfile;
	int				outfile_fd;
	int				*pipefd;
	pid_t			last_pid;
	t_cmd			*cmd;
	char			**envp;
	int				pos;
	int				size;
}					t_pipex;

/**********#=====FILE_MAIN.C=====#**********/
int					main(int ac, char *av[], char **envp);
int					execute_pipex(t_pipex *pipex);
int					init_pipex(t_pipex *pipex, char *av[], int ac,
						char **environement);
int					init_cmd(t_pipex *pipex, t_cmd **cmd, char *av[]);

/**********#=====UTILS.C=====#**********/
void				ft_cmdadd_back(t_cmd **cmd, t_cmd *new);
t_cmd				*ft_cmdnew(char *content);
int					ft_cmdsize(t_cmd *cmd);
void				free_all(t_pipex *pipex);
void				free_tab(char **tab);

/**********#=====CHILD.C=====#**********/
void				first_child(t_pipex *pipex, int pipefd[2]);
void				last_child(t_pipex *pipex, t_cmd *cmd, int pipe[2]);
void				exec_first_cmd(t_pipex *pipex, int pipe[2]);
void				exec_last_cmd(t_pipex *pipex, t_cmd *cmd, int pipe[2]);

/**********#=====CHILD_MID.C=====#**********/
void				mid_child(t_pipex *pipex, t_cmd *cmd, int pipe[2],
						int next[2]);
void				exec_mid_cmd(t_pipex *pipex, t_cmd *cmd, int pipe[2],
						int pipe2[2]);
void				call_exec_mid(t_pipex *pipex, int pipe[2]);
void				exec_mid_cmd_sup3(t_pipex *pipex, t_cmd *cmd, int *old_pipe,
						int pipe2[2]);
void				call_exec_mid_sup3(t_pipex *pipex, int pipe[2]);

/**********#=====PATH_AND_EXEC.C=====#**********/
void				exec_cmd(t_pipex *pipex, char **args, char **envp);
char				*search_my_path(char **envp);
char				*build_my_path(char *path, char *cmd);
char				*find_path(char *cmd, char **envp);

/**********#=====CREATE.C=====#**********/
void				redirect_fd(int old_fd, int new_fd);
int					open_file_read(char *infile);
int					open_file_write(char *outfile);
void				create_pipe(int pipefd[2]);
pid_t				create_fork(void);

/**********#=====HERE_DOC.C=====#**********/
void				here_doc(t_pipex *pipex, char *av2);
int					open_file_write_here_doc(char *outfile);
int					init_cmd_here_doc(t_pipex *pipex, t_cmd **cmd, char *av[]);
int					init_pipex_here_doc(t_pipex *pipex, char *av[], int ac,
						char **environement);

#endif