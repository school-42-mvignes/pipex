/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/11 21:51:14 by mvignes           #+#    #+#             */
/*   Updated: 2026/01/12 13:40:08 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

int	init_cmd_here_doc(t_pipex *pipex, t_cmd **cmd, char *av[])
{
	int		i;
	t_cmd	*new;

	i = 0;
	while (i < pipex->size)
	{
		new = ft_cmdnew(av[i + 3]);
		if (!new)
			return (0);
		ft_cmdadd_back(cmd, new);
		i++;
	}
	return (42);
}

int	init_pipex_here_doc(t_pipex *pipex, char *av[], int ac, char **environement)
{
	t_cmd	*cmd;

	cmd = NULL;
	pipex->size = ac - 4;
	pipex->outfile = av[ac - 1];
	pipex->envp = environement;
	if (!init_cmd_here_doc(pipex, &cmd, av))
		return (0);
	pipex->cmd = cmd;
	return (1);
}

int	open_file_write_here_doc(char *outfile)
{
	int	fd;

	fd = open(outfile, O_CREAT | O_WRONLY | O_APPEND, 0644);
	if (fd == -1)
	{
		perror("outfile");
		return (-1);
	}
	return (fd);
}

void	here_doc(t_pipex *pipex, char *av2)
{
	char	*line;

	pipex->infile = ".here_doc";
	pipex->infile_fd = open(".here_doc", O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (pipex->infile_fd == -1)
		exit(EXIT_FAILURE);
	while (1)
	{
		write(1, "here_doc =", 10);
		line = get_next_line(0);
		if (!ft_strncmp(av2, line, ft_strlen(av2)))
			break ;
		else
			write(pipex->infile_fd, line, ft_strlen(line));
		free(line);
	}
	free(line);
	close(pipex->infile_fd);
}

/*
dans le main ;
	if (!ft_strncmp(av[1], "here_doc", 8))
		delete_here_doc(pipex);
void	delete_here_doc(t_pipex pipex)
{
	unlink(".here_doc");
} */
