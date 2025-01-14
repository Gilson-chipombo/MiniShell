/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 18:40:30 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/01/13 18:40:32 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_cd(t_shell **exec, t_vars *var)
{
	if (exec[var->i]->cmd_args[1] == NULL
		|| exec[var->i]->cmd_args[1][0] == '\0'
		|| exec[var->i]->cmd_args[1][0] == ';')
		return ;
	if (exec[var->i]->cmd_args[1] != NULL)
	{
		if (chdir(exec[var->i]->cmd_args[1]) == -1)
		{
			ft_putstr_fd("bash: cd: ", 2);
			exec[var->i]->status->exit_status = 1;
			perror(exec[var->i]->cmd_args[1]);
		}
	}
}

int	others_builtins(t_shell **exec, t_vars *var)
{
	if (ft_strncmp(exec[var->i]->cmd_args[0], "cd", 3) == 0)
	{
		ft_cd(exec, var);
		return (1);
	}
	if (ft_strncmp(exec[var->i]->cmd_args[0], "exit", 3) == 0)
	{
		ft_exit(exec[var->i]);
		return (1);
	}
	return (0);
}

int	exec_builting(t_shell **exec, t_vars *var, t_shell *data)
{
	exec[var->i]->status = data->status;
	if (ft_strncmp(exec[var->i]->cmd_args[0], "export", 6) == 0)
	{
		if (exec[var->i]->cmd_args[1] != NULL)
		{
			ft_export(exec[var->i]);
			return (1);
		}
	}
	else if (ft_strncmp(exec[var->i]->cmd_args[0], "unset", 5) == 0)
	{
		ft_unset(exec[var->i]->cmd_args);
		return (1);
	}
	else if (ft_strncmp(exec[var->i]->cmd_args[0], "history", 7) == 0)
	{
		print_history();
		return (1);
	}
	if (others_builtins(exec, var))
		return (1);
	return (0);
}
