/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dnahon <dnahon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 18:37:50 by kiteixei          #+#    #+#             */
/*   Updated: 2025/07/07 22:48:44 by dnahon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

void	open_files(char *infile, char *outfile, t_fd *fd)
{
	fd->fd_in = open(infile, O_RDONLY);
	if (fd->fd_in == -1)
		perror(infile);
	fd->fd_out = open(outfile, O_CREAT | O_TRUNC | O_WRONLY, 0644);
	if (fd->fd_out == -1)
		perror(outfile);
}

pid_t	first_child(char **av, char **envp, t_fd *fd)
{
	pid_t	pid1;

	pid1 = 0;
	if (fd->fd_in != -1)
	{
		pid1 = fork();
		if (pid1 == 0)
		{
			dup2(fd->fd_in, 0);
			dup2(fd->pipefd[1], 1);
			close2(fd->fd_in);
			close2(fd->fd_out);
			close2(fd->pipefd[0]);
			close2(fd->pipefd[1]);
			if (av[2][0])
				execute_cmd(av[2], envp);
		}
	}
	return (pid1);
}

pid_t	second_child(char **av, char **envp, t_fd *fd)
{
	pid_t	pid2;

	pid2 = fork();
	if (pid2 == 0)
	{
		if (fd->fd_out == -1)
		{
			close2(fd->fd_in);
			close2(fd->fd_out);
			close2(fd->pipefd[0]);
			close2(fd->pipefd[1]);
			exit(1);
		}
		dup2(fd->pipefd[0], 0);
		dup2(fd->fd_out, 1);
		close2(fd->fd_in);
		close2(fd->fd_out);
		close2(fd->pipefd[0]);
		close2(fd->pipefd[1]);
		if (av[3][0])
			execute_cmd(av[3], envp);
	}
	return (pid2);
}
