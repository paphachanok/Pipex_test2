/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prepare_pipex.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ppoti <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/25 11:21:24 by ppoti             #+#    #+#             */
/*   Updated: 2023/08/25 11:26:12 by ppoti            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static int	ft_count_word(char *s, char c)
{
	size_t	i;
	size_t	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		while (s[i] == c && s[i])
			i++;
		if (s[i])
			count++;
		while (s[i] != c && s[i])
			i++;
	}
	return (count);
}

int	*ft_arg_per_cmd(int ac, char **av)
{
	int	i;
	int	j;
	int	*result;

	result = (int *)malloc(sizeof(int *) * (ac - 3 + 1));
	i = 0;
	j = 2;
	while (j < ac - 1)
	{
		result[i] = ft_count_word(av[j], ' ');
		i++;
		j++;
	}
	return (result);
}

// ./pipex infile "cat" "head -l 5" "wc -l"  outfile
// {{"cat", NULL}, {"head", "-n", "5", NULL}, {"wc", "-l", NULL}, NULL} -> char ***cmd_args
void	ft_malloc_args(int ac, char **av, t_pipex *pi_pex)
{
	int	i;

	i = 0;
	pi_pex->cmd_num = ac - 3;
	pi_pex->arg_per_cmd = ft_arg_per_cmd(ac, av);
	pi_pex->cmd_args = (char ***)malloc(sizeof(char **)
			* (pi_pex->cmd_num + 1));
	if (pi_pex->cmd_args == NULL)
	{
		free(pi_pex->cmd_args);
		exit(1);
	}
	pi_pex->cmd_args[pi_pex->cmd_num] = NULL;
}

void	ft_prepare_pipex(int ac, char **av, t_pipex *pi_pex)
{
	pi_pex->ac = ac;
	// pi_pex->infile = av[1];
	// pi_pex->outfile = av[ac - 1];
	printf("ac => %d\n", pi_pex->ac);
	ft_malloc_args(ac, av, pi_pex);
	pi_pex->cmd_path = (char **)malloc(sizeof(char *) * (pi_pex->cmd_num + 1));
}
