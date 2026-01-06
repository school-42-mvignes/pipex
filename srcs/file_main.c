/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_main.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 11:56:50 by vignesmatth       #+#    #+#             */
/*   Updated: 2026/01/06 13:23:15 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../pipex.h"

/*la sainte commande : ./pipex infile "ls -l" "wc -w -l" outfile*/

int	size_cmd(int ac)
{
	return (ac - 3);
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

t_cmd	*ft_cmdnew(char *content, int i)
{
	t_cmd	*element;

	element = malloc(sizeof(t_cmd));
	if (!element)
		return (0);
	element->args = ft_split(content, ' ');
    element->pos = i;
    printf("i dans la fonction cmd new ===== a %d\n", i);
	element->next = 0;
	return (element);
}

void init_cmd(t_pipex *pipex, t_cmd **cmd, char *av[])
{
    int     i;
    t_cmd   *new;

    i = 0;
    while (i < pipex->size)
    {
        printf("i + 1 ===== a %d\n", i + 1);
        new = ft_cmdnew(av[i + 2], i + 1);
        if (!new)
            return;
        ft_cmdadd_back(cmd, new);
        i++;
    }
}

void init_pipex(t_pipex *pipex, char *av[], int ac)
{
    t_cmd *cmd = NULL;

    pipex->size = ac - 3;
    pipex->file1 = av[1];
    pipex->file2 = av[ac - 1];
    init_cmd(pipex, &cmd, av);
    pipex->cmd = cmd;
}


static void print_manager(t_pipex *pipex)
{
    int     i;
    int     j;
    t_cmd   *tmp;
    
    if (!pipex->cmd)
    {
        printf("pipex->cmd est NULL\n");
        return;
    }
    j = 1;
    printf("file1 = %s\nfile2 = %s\n", pipex->file1, pipex->file2);
    tmp = pipex->cmd;
    
    while (tmp)
    {   
        printf("Commande %d\n", pipex->cmd->pos);
        if (!tmp->args)
        {
            printf("args est NULL pour la commande %d\n", pipex->cmd->pos);
            break;
        }
        i = 0;
        while (tmp->args[i])
        {
            printf("  args[%d] = %s\n", i, tmp->args[i]);
            i++;
        }
        tmp = tmp->next;
        j++;
    }
}

void free_all(t_pipex *pipex)
{
    t_cmd *tmp;
    t_cmd *next;
    int i;

    tmp = pipex->cmd;
    while (tmp)
    {
        i = 0;
        while (tmp->args[i])
            free(tmp->args[i++]);
        free(tmp->args);
        next = tmp->next;
        free(tmp);
        tmp = next;
    }
    free(pipex);
}

char	*trouve_mon_path(char **envp)
{
	int	i;

	i = 0;
	while (envp[i])
	{
		if (strncmp(envp[i], "PATH=", 5) == 0)
			return (envp[i]); // renvoyer + 5
		i++;
	}
	return (NULL);
}

char *buildmonpath(char *path, char *cmd)
{
    char *tmp;
    char *full_path;

    tmp = ft_strjoin(path, "/");
    if (!tmp)
        return (NULL);
    full_path = ft_strjoin(tmp, cmd);
    free(tmp);
    return (full_path);
}


char	*find_path(char *cmd, char **envp)
{
	int		i;
	char	*tmp;
	char	**tab_path;
	char	*path_complet;

	tmp = trouve_mon_path(envp);
	path_complet = ft_substr(tmp, 5, ft_strlen(tmp) - 5);
	if (!path_complet || !tmp)
		return (NULL);
	printf("path_complet = %s\n", path_complet);
	tab_path = ft_split(path_complet, ':');
	free(path_complet);
	if (!tab_path)
		return (NULL);
	i = 0;
	while (tab_path[i]) // créer une autre fonction mais la je vais dodo la flemme frero + aussi un free tab
	{
		tmp = buildmonpath(tab_path[i], cmd);
	    if (!tmp)
			return (NULL); //ptn faut tout free mais j'ai po la place
		if (access(tmp, X_OK) == 0)
			return (tmp); //ptn faut tout free mais j'ai po la place
		free(tmp);
		i++;
	}
	return (NULL);
}

void	execute_pipex(t_pipex *pipex, char **envp)
{
	char	*cmd_ex;

	(void)cmd_ex;
	cmd_ex = find_path(pipex->cmd->args[0], envp);
	printf("\n\ncmd = %s\n", cmd_ex);
	/*
	Ouvrir le fichier
	Créer le pipe
	créer les efnants
	*/
}

int main(int ac, char *av[], char **envp)
{
    t_pipex *pipex;

    if (ac != 5)
        return (1);

    pipex = malloc(sizeof(t_pipex));
    if (!pipex)
        return (1);
    init_pipex(pipex, av, ac);
    print_manager(pipex);
	execute_pipex(pipex, envp);
	free_all(pipex);
    return (0);
}
