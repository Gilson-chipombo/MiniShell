/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 16:18:33 by gbravo-f          #+#    #+#             */
/*   Updated: 2025/01/13 16:18:37 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_export(void)
{
	extern char	**environ;
	char		*equal_sign;
	t_vars		var;

	var.i = 0;
	while (environ[++var.i] != NULL)
		;
	ft_sort(var.i, environ);
	var.i = -1;
	while (environ[++var.i] != NULL)
	{
		equal_sign = ft_strchr(environ[var.i], '=');
		var.name = ft_strndup(environ[var.i], equal_sign - environ[var.i]);
		var.value = ft_strdup(equal_sign + 1);
		if (ft_strchr(environ[var.i], ' ') == NULL)
			printf("declare -x %s=\"%s\"\n", var.name, var.value);
		else
			printf("declare -x %s\n", var.name);
		free(var.value);
		free(var.name);
	}
}

void	show_export(t_shell *data)
{
	int	fd;

	fd = -1;
	if (data->outfile)
	{
		if (data->append_outfile)
			fd = open(data->outfile, O_WRONLY | O_CREAT | O_APPEND, 0644);
		else
			fd = open(data->outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	if (data->is_pipe)
		dup2(data->is_pipe, STDOUT_FILENO);
	print_export();
	if (data->outfile || data->is_pipe)
		exit(0);
}

int	is_valid_var_name_and_value(const char *var, const char *value)
{
	int	i;

	i = -1;
	if (!ft_isalpha(var[0]) && var[0] != '_')
		return (0);
	while (var[++i] != '\0')
	{
		if (!ft_isalnum(var[i]) && var[i] != '_')
			return (0);
	}
	i = -1;
	while (value[++i] != '\0')
	{
		if (ft_isspace(value[i]))
			return (0);
	}
	return (1);
}

void	set_environment_variable(char *name, char *value, t_shell *data)
{
	if (is_valid_var_name_and_value(name, value))
	{
		if (setenv(name, value, 1) == -1)
		{
			data->status->exit_status = 1;
			printf("Something was wrong trying expoort %s", name);
		}
	}
	else
	{
		data->status->exit_status = 1;
		printf("export: '%s': not a valid identifier\n", name);
	}
}

void	ft_export(t_shell *data)
{
	t_vars	var;

	var.i = 0;
	if (data->cmd_args[++var.i] == NULL)
	{
		show_export(data);
		return ;
	}
	while (data->cmd_args[var.i] != NULL)
	{
		var.name = data->cmd_args[var.i];
		if (check_alpha(var.name))
			break ;
		var.equal_sign_pos = ft_strchr(data->cmd_args[var.i], '=');
		if (var.equal_sign_pos != NULL)
		{
			*var.equal_sign_pos = '\0';
			var.value = var.equal_sign_pos + 1;
			set_environment_variable(var.name, var.value, data);
		}
		else
			set_environment_variable(var.name, "", data);
		var.i++;
	}
}

/*t_vars	var;
	var.i = 0;
	if (data->cmd_args[++var.i] == NULL)
		show_export(data);
	else
	{
		while (data->cmd_args[var.i] != NULL)
		{
			var.equal_sign_pos = strchr(data->cmd_args[var.i], '=');
			if (var.equal_sign_pos != NULL)
			{
				*var.equal_sign_pos = '\0';
				var.name = data->cmd_args[var.i];
				var.value = var.equal_sign_pos + 1;
				if (setenv(var.name, var.value, 1) == -1)
					perror("setenv failed");
			}
			else
			{
				var.name = data->cmd_args[var.i];
				if (setenv(var.name, "", 1) == -1)
					perror("setenv failed");
			}
			var.i++;
		}
		setenv("Gilson=", "12", 1);
	}*/
