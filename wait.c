/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wait.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhandaq <mkhandaq@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 15:37:14 by mkhandaq          #+#    #+#             */
/*   Updated: 2026/01/19 16:19:01 by mkhandaq         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	wait_process(pid_t pid2)
{
	int	status;
	int	check;
	int	exit_status;

	while (1)
	{
		check = waitpid(-1, &status, 0);
		if (check == -1)
			break ;
		if (pid2 == check)
			exit_status = status;
	}
	if (WIFEXITED(exit_status))
		exit(WEXITSTATUS(exit_status));
	exit(1);
}
