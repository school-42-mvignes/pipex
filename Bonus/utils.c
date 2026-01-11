/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 17:55:18 by mvignes           #+#    #+#             */
/*   Updated: 2026/01/11 19:04:00 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	ft_cmdadd_back(t_cmd **cmd, t_cmd *new)
{
	t_cmd	*last;

	if (!cmd || !new)
		return ;
	if (!*cmd)
	{
		*cmd = new;
		return ;
	}
	last = *cmd;
	while (last->next)
		last = last->next;
	last->next = new;
}

int	ft_cmdsize(t_cmd *cmd)
{
	int	i;

	i = 0;
	while (cmd)
	{
		i++;
		cmd = cmd->next;
	}
	return (i);
}

t_cmd	*ft_cmdnew(char *content)
{
	t_cmd	*element;

	element = malloc(sizeof(t_cmd));
	if (!element)
		return (0);
	element->args = ft_split(content, ' ');
	if (!element->args)
		return (0);
	element->next = 0;
	return (element);
}

void	free_all(t_pipex *pipex)
{
	t_cmd	*tmp;
	t_cmd	*next;
	int		i;

	tmp = pipex->cmd;
	while (tmp)
	{
		if (tmp->args)
		{
			i = 0;
			while (tmp->args[i])
				free(tmp->args[i++]);
			free(tmp->args);
		}
		next = tmp->next;
		free(tmp);
		tmp = next;
	}
	free(pipex);
}

void	free_tab(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
		free(tab[i++]);
	free(tab);
}
