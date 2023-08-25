/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ppoti <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/19 16:44:46 by ppoti             #+#    #+#             */
/*   Updated: 2023/08/25 11:25:31 by ppoti            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


# ifndef PIPEX_H
# define PIPEX_H

# include "../libft/libft.h"
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/types.h>

// # include <sys/wait.h>
// # include <sys/stat.h>
// # include <fcntl.h>

typedef struct s_pipex
{
	int		ac;
	char	*infile;
	char	*outfile;
	int		cmd_num;
	int		*arg_per_cmd;
	char	***cmd_args;
	char	**cmd_path;
} t_pipex;

void	ft_prepare_pipex(int ac, char **av, t_pipex *pi_pex);

void	ft_parse_args(char **av, t_pipex *pi_pex);
char	*ft_getenv(char *name, char **env);
void	ft_parse_path(char **env, t_pipex *pi_pex);

void	ft_execute(t_pipex *pi_pex, pid_t *pid, int *fd, int i);

void	free_2d(char **array);
void	ft_cleanup(t_pipex *pi_pex);
void	exit_error(char *str, t_pipex *pi_pex, pid_t *pid);

#endif
