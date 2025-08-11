/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dnahon <dnahon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 15:53:10 by dnahon            #+#    #+#             */
/*   Updated: 2025/07/08 15:56:45 by dnahon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

void	t(int a)
{
	(void)a;
}

void	close2(int fd)
{
	if (fd >= 2)
		close(fd);
}

int	main(int ac, char **av, char **envp)
{
	t_fd	fd;
	int		status;
	pid_t	pid1;
	pid_t	pid2;

	status = 0;
	if (ac != 5)
		exit((write(2, "Usage: ./pipex infile \"cmd1\" \"cmd2\" outfile\n", 44),
				1));
	pipe(fd.pipefd);
	open_files(av[1], av[4], &fd);
	pid1 = first_child(av, envp, &fd);
	pid2 = second_child(av, envp, &fd);
	close(fd.pipefd[0]);
	close(fd.pipefd[1]);
	if (fd.fd_in >= 2)
		close(fd.fd_in);
	close(fd.fd_out);
	if (pid2 > 0)
		waitpid(pid2, &status, 0);
	if (pid1 > 0)
		waitpid(pid1, NULL, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}
