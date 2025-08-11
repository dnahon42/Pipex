/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dnahon <dnahon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:10:17 by dnahon            #+#    #+#             */
/*   Updated: 2025/07/07 22:47:04 by dnahon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include "../libft/includes/libft.h"
# include <errno.h>
# include <sys/wait.h>

typedef struct t_fd
{
	int		fd_in;
	int		fd_out;
	int		pipefd[2];
}			t_fd;

typedef struct t_ex
{
	char	**cmdargs;
	char	**paths;
	char	*cmd_path;
	ssize_t	i;
	char	*full_cmd;
	int		errcode;
}			t_data;

void		t(int a);
void		open_files(char *infile, char *outfile, t_fd *fd);
pid_t		first_child(char **av, char **envp, t_fd *fd);
pid_t		second_child(char **av, char **envp, t_fd *fd);
void		execute_cmd(char *cmd, char **envp);
char		**get_path(char **envp);
int			is_abs_path(char *cm);
char		*get_absolute_path(char *cmd, char *path);
void		exec_loop(char *cmd, char **envp, t_data *ex);
void		ft_error(char *cmd);
void		close2(int fd);

#endif
