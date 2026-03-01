/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhandaq <mkhandaq@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 20:47:36 by mkhandaq          #+#    #+#             */
/*   Updated: 2026/01/19 16:14:58 by mkhandaq         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include "libft/libft.h"
# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <fcntl.h>
# include <sys/wait.h>

typedef struct s_struct
{
	pid_t	pid1;
	pid_t	pid2;
	int		status;
	int		exit_code;
}	t_struct;

void	print_error(char *error_msg, int ex, char **str, int fd[]);
void	print_perror(char *error_msg, int fd[], int file, int is_true);
void	free_2d(char **str);
void	close_fd(int fd[]);
void	exit_status(char *error_msg, int exit_status, char **str, char *str1);
void	wait_process(pid_t pid2);

#endif