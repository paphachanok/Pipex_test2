/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_av.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ppoti <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/25 02:03:27 by ppoti             #+#    #+#             */
/*   Updated: 2023/08/25 12:17:16 by ppoti            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

// {{"cat", NULL}, {"head", "-n", "5", NULL}, {"wc", "-l", NULL}, NULL} -> char ***cmd_args
void	ft_parse_args(char **av, t_pipex *pi_pex)
{
	int	i;
	int	j;

	i = 0;
	j = 2;
	while (i < pi_pex->cmd_num)
	{
		pi_pex->cmd_args[i] = ft_split(av[j], ' ');
		if (pi_pex->cmd_args[i] == NULL)
			exit_error("pipex: ft_split() for pi_pex->cmd_args[i] failed",
				pi_pex, NULL);
		// printf("---> %s\n", pi_pex->cmd_args[i][0]);
		i++;
		j++;
	}
	pi_pex->cmd_args[i] = NULL; // Terminate the array of arguments
}

char	*ft_getenv(char *name, char **env)
{
	int		i;
	int		j;
	char	*tmp;

	i = 0;
	while (env[i])
	{
		j = 0;
		while (env[i][j] && env[i][j] != '=')
			j++;
		tmp = ft_substr(env[i], 0, j);
		if (ft_strncmp(tmp, name, 4) == 0)
		{
			free(tmp);
			return (&env[i][j + 1]);
		}
		free (tmp);
		i++;
	}
	return (NULL);
}

void	ft_parse_path(char **env, t_pipex *pi_pex)
{
	int		i;
	int		j;
	char	*tmp;
	char*	cmd_wth_path;
	char	**paths;

	i = 0;
	paths = ft_split(ft_getenv("PATH", env), ':');
	while (i < pi_pex->cmd_num)
	{
		j = 0;
		while (paths[j])
		{
			tmp = ft_strjoin(paths[j], "/");
			cmd_wth_path = ft_strjoin(tmp, pi_pex->cmd_args[i][0]);
			// printf("--> %s\n", paths[j]);
			// printf("--> %s\n", tmp);
			if (access(cmd_wth_path, F_OK | X_OK) != -1)
			{
				// printf(" --> %s\n", cmd_wth_path);
				pi_pex->cmd_path[i] = cmd_wth_path;
				// printf(" --> %s\n", pi_pex->cmd_path[i]);
				break;
			}
			j++;
		}
		free(tmp);
		free(cmd_wth_path);
		i++;
	}
	free_2d(paths);
	pi_pex->cmd_path[i] = NULL;
}
