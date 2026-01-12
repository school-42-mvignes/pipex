/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/11 21:51:14 by mvignes           #+#    #+#             */
/*   Updated: 2026/01/12 02:54:39 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	here_doc(t_pipex *pipex, char *av2)
{
	char	*line;

	(void)av2;
	pipex->infile = ".here_doc";
	pipex->infile_fd = open(".here_doc", O_CREAT | O_WRONLY | O_APPEND, 0644);
	if (pipex->infile_fd == -1)
		exit(EXIT_FAILURE);
	printf("limiter = %s\n", av2);
	// av2 = ft_strjoin(av2, '\n');
	while (ft_strncmp(av2, line, ft_strlen(av2)))
	{
		line = get_next_line(0);
		// if (!line)
		// 	exit(EXIT_FAILURE);
		printf("line = %s\n", line);
		write(pipex->infile_fd, line, ft_strlen(line) + 1);
	}
	// free(av2);
}

void	delete_here_doc(t_pipex pipex)
{
	unlink(".here_doc");
}
