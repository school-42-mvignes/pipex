/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 18:03:37 by mvignes           #+#    #+#             */
/*   Updated: 2026/01/12 13:03:57 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	first_child(t_pipex *pipex, int pipefd[2])
{
	pipex->infile_fd = open_file_read(pipex->infile);
	close(pipefd[0]);
	if (pipex->infile_fd == -1)
	{
		free_all(pipex);
		close(pipefd[1]);
		exit(EXIT_FAILURE);
	}
	redirect_fd(pipex->infile_fd, STDIN_FILENO);
	redirect_fd(pipefd[1], STDOUT_FILENO);
	close(pipefd[0]);
	pipex->pos = 0;
	exec_cmd(pipex, pipex->cmd->args, pipex->envp);
}

void	exec_first_cmd(t_pipex *pipex, int pipe[2])
{
	pid_t	pid;

	create_pipe(pipe);
	pid = create_fork();
	if (pid == 0)
		first_child(pipex, pipe);
	close(pipe[1]);
}

void	last_child(t_pipex *pipex, t_cmd *cmd, int pipe[2])
{
	close(pipe[1]);
	redirect_fd(pipe[0], STDIN_FILENO);
	if (!ft_strncmp(pipex->infile, ".here_doc", 8))
		pipex->outfile_fd = open_file_write_here_doc(pipex->outfile);
	else
		pipex->outfile_fd = open_file_write(pipex->outfile);
	if (pipex->outfile_fd == -1)
	{
		close(pipe[0]);
		free_all(pipex);
		exit(EXIT_FAILURE);
	}
	redirect_fd(pipex->outfile_fd, STDOUT_FILENO);
	exec_cmd(pipex, cmd->args, pipex->envp);
}

void	exec_last_cmd(t_pipex *pipex, t_cmd *cmd, int pipe[2])
{
	pid_t	pid;

	pid = create_fork();
	if (pid == 0)
		last_child(pipex, cmd, pipe);
	pipex->last_pid = pid;
	close(pipe[0]);
	close(pipe[1]);
}
