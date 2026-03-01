/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhandaq <mkhandaq@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/14 19:06:02 by mkhandaq          #+#    #+#             */
/*   Updated: 2026/02/24 10:45:20 by mkhandaq         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	*get_path_helper(char	**path, char *cmd)
{
	int		i;
	char	*whole_path;
	char	*tmp;

	i = 0;
	while (path[i])
	{
		tmp = ft_strjoin(path[i], "/");
		whole_path = ft_strjoin(tmp, cmd);
		free (tmp);
		if (!access(whole_path, X_OK))
		{
			free_2d (path);
			return (whole_path);
		}
		free(whole_path);
		i++;
	}
	free_2d(path);
	return (NULL);
}

char	*get_path(char *cmd, char **ev)
{
	char	**path;
	int		i;

	if (!cmd || !ev)
		return (NULL);
	if (!access(cmd, X_OK))
		return (cmd);
	i = 0;
	while (ev[i] && ft_strncmp (ev[i], "PATH=", 5))
		i++;
	if (!ev[i])
		return (NULL);
	path = ft_split (ev[i] + 5, ':');
	if (!path || !(*path))
		return (NULL);
	return (get_path_helper(path, cmd));
}

void	in_child(int fd[2], char **argv, char **ev)
{
	int		in_file;
	char	*path;
	char	**cmd;

	in_file = open(argv[1], O_RDONLY);
	if (in_file == -1)
		print_perror(argv[1], fd, in_file, 1);
	if (dup2(in_file, 0) == -1)
		print_perror("infile dup2 failed\n", fd, in_file, 1);
	if (dup2(fd[1], 1) == -1)
		print_perror("dup2 failed\n", fd, in_file, 1);
	cmd = ft_split(argv[2], ' ');
	if (!cmd)
		print_perror("split failed\n", fd, in_file, 1);
	path = get_path(cmd[0], ev);
	if (!path || !*path)
	{
		close(in_file);
		ft_putstr_fd(cmd[0], 2);
		print_error(": command not found", 127, cmd, fd);
	}
	close_fd(fd);
	close(in_file);
	execve(path, cmd, ev);
	exit_status("command exists but not executable\n", 126, cmd, path);
}

void	out_child(int fd[2], char **argv, char **ev)
{
	int		out_file;
	char	*path;
	char	**cmd;

	out_file = open(argv[4], O_WRONLY | O_TRUNC | O_CREAT, 0644);
	if (out_file == -1)
		print_perror(argv[4], fd, out_file, 1);
	if (dup2(fd[0], 0) == -1)
		print_perror ("dup2 failed\n", fd, out_file, 1);
	if (dup2(out_file, 1) == -1)
		print_perror ("dup2 failed\n", fd, out_file, 1);
	cmd = ft_split(argv[3], ' ');
	if (!cmd)
		print_perror ("split failed\n", fd, out_file, 1);
	path = get_path(cmd[0], ev);
	if (!path || !*path)
	{
		close (out_file);
		ft_putstr_fd(cmd[0], 2);
		print_error (": command not found", 127, cmd, fd);
	}
	close_fd (fd);
	close (out_file);
	execve (path, cmd, ev);
	exit_status("command exists but not executable\n", 126, cmd, path);
}

int	main(int ac, char **av, char **ev)
{
	int			fd[2];
	t_struct	obj;

	if (ac != 5)
		exit_status("Usage: File1 CMD1 CMD2 File2\n", 1, NULL, NULL);
	if (pipe(fd) == -1)
		exit_status("Pipe falied", 1, NULL, NULL);
	obj.pid1 = fork();
	if (obj.pid1 == -1)
		print_perror("fork failed\n", fd, fd[0], 0);
	if (obj.pid1 == 0)
		in_child(fd, av, ev);
	obj.pid2 = fork();
	if (obj.pid2 == -1)
		print_perror("fork failed\n", fd, fd[0], 0);
	if (obj.pid2 == 0)
		out_child(fd, av, ev);
	close_fd(fd);
	wait_process(obj.pid2);
}
