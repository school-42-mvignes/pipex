/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_main.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vignesmattheu <vignesmattheu@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 11:56:50 by vignesmatth       #+#    #+#             */
/*   Updated: 2026/01/05 21:29:53 by vignesmatth      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../pipex.h"

/* 
int	size_cmd(char *av[], int ac)
{
	int	i;
	int	size;
	
	i = 2;
	size = 0;
	while (av[i] <= av[ac - 3])
		size++;
	return (size);
}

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

t_cmd	*ft_cmdnew(char *content)
{
	t_cmd	*element;

	element = malloc(sizeof(t_cmd));
	if (!element)
		return (0);
	element->cmd = content;
	element->param = 0;
	element->next = 0;
	return (element);
}

int	init_param(t_list **param, char *av)
{
	t_list	*new;

	new = NULL;
	if (access(av, R_OK) == 0 && access(av, X_OK) == 0)
	{
		new = ft_lstnew(av);
		ft_lstadd_back(param, new);
		return (1);
	}
	return (0);
}

void	init_cmd(t_cmd **cmd, char *av[], int size)
{
	int		i;
	t_cmd	*new;
	t_list	*param;

	i = 0;
	while (size > 0)
	{
		if (access(av, R_OK) == 0 && access(av, X_OK) == 0)
		{
			new = ft_cmdnew(av[i++]);
			ft_cmdadd_back(cmd, new);
			while (init_param(&param, av[i++]));
		}
		else
			//creer une fonction gerant les erreurs
		size--;
	}
}

t_pipex	init_pipex(t_pipex **pipex, char *av[], int ac)
{
	t_cmd	*cmd;
	int		size;
	
	size = size_cmd(*av, ac);
	(*pipex)->file1 = av[1];
	(*pipex)->file1 = av[ac - 1];
	init_cmd(&cmd, *av, size);
}

void	ft_cmdclear(t_cmd **cmd)
{
	t_cmd	*tmp;

	if (!cmd)
		return ;
	while (*cmd)
	{
		tmp = (*cmd)->next;
		ft_lstclear((*cmd)->param);
		free(*cmd);
		*cmd = tmp;
	}
}

void	free_all(t_pipex **pipex)
{
	while ((*pipex)->cmd)
	{		
		ft_cmdclear((*pipex)->cmd);
	}
}

int	main(int ac, char *av[])
{
	t_pipex	*pipex;

	if (ac <= 4)
		return (1);
	init_pipex(&pipex, *av, ac);
	//execute_pipex();  pas encore fait
	free_all(&pipex); // a finir
}
 */