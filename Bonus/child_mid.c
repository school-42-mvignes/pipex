/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_mid.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/11 18:47:44 by mvignes           #+#    #+#             */
/*   Updated: 2026/01/11 19:03:46 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	mid_child(t_pipex *pipex, t_cmd *cmd, int pipe[2], int next[2])
{
	close(pipe[1]);
	redirect_fd(pipe[0], STDIN_FILENO);
	close(next[0]);
	redirect_fd(next[1], STDOUT_FILENO);
	exec_cmd(pipex, cmd->args, pipex->envp);
}

void	exec_mid_cmd(t_pipex *pipex, t_cmd *cmd, int pipe[2], int pipe2[2])
{
	pid_t	pid;

	create_pipe(pipe2);
	pid = create_fork();
	if (pid == 0)
		mid_child(pipex, cmd, pipe, pipe2);
	close(pipe[0]);
	close(pipe2[1]);
}

void	call_exec_mid(t_pipex *pipex, int pipe[2])
{
	t_cmd	*tmp;
	int		pipe2[2];
	int		i;

	tmp = pipex->cmd->next;
	i = 1;
	while (i < pipex->size - 1)
	{
		exec_mid_cmd(pipex, tmp, pipe, pipe2);
		pipe[0] = pipe2[0];
		pipe[1] = pipe2[1];
		tmp = tmp->next;
		i++;
	}
}

void	exec_mid_cmd_sup3(t_pipex *pipex, t_cmd *cmd, int *old_pipe,
		int pipe2[2])
{
	pid_t	pid;

	create_pipe(pipe2);
	pid = create_fork();
	if (pid == 0)
	{
		close(pipe2[0]);
		redirect_fd(*old_pipe, STDIN_FILENO);
		redirect_fd(pipe2[1], STDOUT_FILENO);
		exec_cmd(pipex, cmd->args, pipex->envp);
	}
	close(*old_pipe);
	close(pipe2[1]);
}

void	call_exec_mid_sup3(t_pipex *pipex, int pipe[2])
{
	t_cmd	*tmp;
	int		pipe2[2];
	int		i;

	tmp = pipex->cmd->next;
	i = 1;
	while (i < pipex->size - 1)
	{
		exec_mid_cmd_sup3(pipex, tmp, &pipe[0], pipe2);
		pipe[0] = pipe2[0];
		tmp = tmp->next;
		i++;
	}
}
