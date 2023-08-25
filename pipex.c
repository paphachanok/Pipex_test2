/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ppoti <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/19 16:44:42 by ppoti             #+#    #+#             */
/*   Updated: 2023/08/25 12:43:04 by ppoti            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//    ./pipex infile "ls -l" "wc -l" outfile
//    ./pipex infile cmd1 cmd2 cmd3 ... cmdn outfile

#include "pipex.h"

int	main(int ac, char **av, char **env)
{
	int		pipefd[2];
	/*
		pid_t -> data type stands for process identification & used to represent process ids
		Whenever, we want to declare a variable
		that is going to be deal with the process ids
		we can use pid_t data type.
	*/
	pid_t	*pid;
	t_pipex	pi_pex;
	// int		i;


	// init
	// i = 0;
	ft_prepare_pipex(ac, av, &pi_pex);
	// ft_parse_args(av, &pi_pex);  // {{"cat", NULL}, {"head", "-n", "5", NULL}, {"wc", "-l", NULL}, NULL} -> char ***cmd_args
	ft_parse_path(env, &pi_pex);  // {"/bin/cat", "/usr/bin/wc", NULL}  -> char **cmd_path
	// pid = (pid_t *)malloc(sizeof(pid_t) * (pi_pex.cmd_num - 1));
	// if (!pid)
	// 	exit_error("pipex: malloc pid failed", &pi_pex, &pid);
	// while (i++ < pi_pex.cmd_num)
	// 	ft_execute(&pi_pex, pid, pipefd, i);
	ft_cleanup(&pi_pex);
	// free(pid);
}

	// //print doo
	// 	int		i;
	// 	int		j;

	// 	i = 0;
	// 	while (i < pi_pex.cmd_num)
	// 	{
	// 		j = 0;
	// 		while (j < pi_pex.arg_per_cmd[i])
	// 		{
				// printf("=> %s \n", pi_pex.cmd_args[0][0]);
	// 			j++;
	// 		}
	// 		i++;
	// 	}
