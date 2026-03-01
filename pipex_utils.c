/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhandaq <mkhandaq@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 18:12:23 by mkhandaq          #+#    #+#             */
/*   Updated: 2026/01/19 16:42:37 by mkhandaq         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	print_perror(char *error_msg, int fd[], int file, int is_true)
{
	perror(error_msg);
	if (is_true)
		close(file);
	close_fd(fd);
	exit(1);
}

void	close_fd(int fd[])
{
	close(fd[0]);
	close(fd[1]);
}

void	print_error(char *error_msg, int ex, char **str, int fd[])
{
	close_fd(fd);
	ft_putendl_fd(error_msg, 2);
	free_2d(str);
	exit(ex);
}

void	exit_status(char *error_msg, int exit_status, char **str, char *str1)
{
	ft_putstr_fd(error_msg, 2);
	if (str)
		free_2d(str);
	if (str1)
		free(str1);
	exit (exit_status);
}

void	free_2d(char **str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		free(str[i]);
		i++;
	}
	free(str);
}
