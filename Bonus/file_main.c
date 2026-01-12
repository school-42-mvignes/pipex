/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_main.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 11:56:50 by vignesmatth       #+#    #+#             */
/*   Updated: 2026/01/12 02:51:47 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

int	init_cmd(t_pipex *pipex, t_cmd **cmd, char *av[])
{
	int		i;
	t_cmd	*new;

	i = 0;
	while (i < pipex->size)
	{
		new = ft_cmdnew(av[i + 2]);
		if (!new)
			return (0);
		ft_cmdadd_back(cmd, new);
		i++;
	}
	return (42);
}

int	init_pipex(t_pipex *pipex, char *av[], int ac, char **environement)
{
	t_cmd	*cmd;

	cmd = NULL;
	pipex->size = ac - 3;
	pipex->infile = av[1];
	pipex->outfile = av[ac - 1];
	pipex->envp = environement;
	if (!init_cmd(pipex, &cmd, av))
		return (0);
	pipex->cmd = cmd;
	return (1);
}

static t_cmd	*last_cmd(t_pipex *pipex)
{
	t_cmd	*tmp;

	tmp = pipex->cmd;
	while (tmp->next)
		tmp = tmp->next;
	return (tmp);
}

int	execute_pipex(t_pipex *pipex)
{
	int		pipe[2];
	int		status;
	int		last_status;
	pid_t	finished_pid;

	exec_first_cmd(pipex, pipe);
	if (pipex->size == 3)
		call_exec_mid(pipex, pipe);
	else if (pipex->size > 3)
		call_exec_mid_sup3(pipex, pipe);
	exec_last_cmd(pipex, last_cmd(pipex), pipe);
	while (pipex->size > 0)
	{
		finished_pid = wait(&status);
		if (finished_pid == pipex->last_pid)
			last_status = status;
		pipex->size--;
	}
	if (WIFEXITED(last_status))
		return (WEXITSTATUS(last_status));
	return (1);
}

int	main(int ac, char *av[], char **envp)
{
	t_pipex	*pipex;
	int		status;

	if (ac < 5)
	{
		ft_putendl_fd("Usage: ./pipex infile cmd1 cmd2 outfile", 2);
		return (1);
	}
	pipex = malloc(sizeof(t_pipex));
	if (!pipex)
		return (1);
	if (!ft_strncmp(av[1], "here_doc", 8))
		here_doc(pipex, av[2]);
	if (!init_pipex(pipex, av, ac, envp))
	{
		free(pipex);
		return (1);
	}
	status = execute_pipex(pipex);
	free_all(pipex);
	if (!ft_strncmp(av[1], "here_doc", 8))
		delete_here_doc(pipex);
	return (status);
}
