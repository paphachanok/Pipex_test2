/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_free.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ppoti <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/25 01:59:36 by ppoti             #+#    #+#             */
/*   Updated: 2023/08/25 12:45:55 by ppoti            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	free_2d(char **array)
{
	int	i;

	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

void	ft_cleanup(t_pipex *pi_pex)
{
	int	i;

	i = 0;
	if (pi_pex->cmd_path)
	{
		while (pi_pex->cmd_path)
			free(pi_pex->cmd_path++);
		// free(pi_pex->cmd_path);
	}
	if (pi_pex->cmd_args)
	{
		// if (pi_pex->cmd_args[i])
		// {
		// 	// printf("hello\n");
		// 	while (i < pi_pex->cmd_num)
		// 		free_2d(pi_pex->cmd_args[i++]);
		// }
		free(pi_pex->cmd_args);
	}
	if (pi_pex->arg_per_cmd)
		free(pi_pex->arg_per_cmd);
}

void	exit_error(char *str, t_pipex *pi_pex, pid_t *pid)
{
	ft_putstr_fd(str, STDERR_FILENO);
	ft_cleanup(pi_pex);
	free(pid);
	exit(1);
}
