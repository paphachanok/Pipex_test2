/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ppoti <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/25 10:21:35 by ppoti             #+#    #+#             */
/*   Updated: 2023/08/25 11:25:43 by ppoti            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

// void	ft_execute(t_pipex *pi_pex, pid_t *pid, int *fd, int i)
// {
// 	// pipe() send output of 1st execve() as input to 2nd execve()
// 	if (i == 0)
// 	{
// 		open
// 	}
// 	if (pipe(fd) == -1) // create pipe
// 	{
// 		perror("pipe");
// 		exit(1);
// 	}
// 	pid = fork();
// 		if (pid == 0) // child process
// 		{
// 			close(fd[0]);  // close [read end]
// 			child_process();  // write to send to another end
// 			close(fd[1]);  // close [write end]
// 			exit(0);
// 		}
// 		else if (pid != -1)
// 		{
// 			close(fd[1]); // close [write end]
// 			parent_process(); // execute whatever
// 		}
// }
