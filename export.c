/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbravo-f <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/29 16:35:08 by gbravo-f          #+#    #+#             */
/*   Updated: 2024/10/29 16:35:12 by gbravo-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sh_env(void)
{
	extern char	**environ;
	char		*equal_sign;
	char		*value;
	int			i;

	i = 0;
	while (environ[++i] != NULL)
		;
	ft_sort(i, environ);
	i = -1;
	while (environ[++i] != NULL)
	{
		equal_sign = NULL;
		equal_sign = strchr(environ[i], '=');
		if (equal_sign != NULL)
		{
			if (ft_strchr(environ[i], ' ') == NULL)
			{
				value = strdup(equal_sign + 1);
				if (value[0] != '\0')
					printf("%s\n", environ[i]);
			}
		}
	}
}

void	show_export(void)
{
	extern char	**environ;
	char		*name;
	char		*value;
	char		*equal_sign;
	int			i;

	i = 0;
	while (environ[++i] != NULL)
		;
	ft_sort(i, environ);
	i = -1;
	while (environ[++i] != NULL)
	{
		equal_sign = strchr(environ[i], '=');
		name = strndup(environ[i], equal_sign - environ[i]);
		value = ft_strdup(equal_sign + 1);
		if (ft_strchr(environ[i], ' ') == NULL)
			printf("declare -x %s=\"%s\"\n", name, value);
		else
			printf("declare -x %s\n", name);
	}
}

int	ft_check_env_var(char **comand, int pos)
{
	int			i;
	int			name_len;
	char		*equal_sign;
	char		*name;
	extern char	**environ;

	i = -1;
	equal_sign = ft_strchr(comand[pos], '=');
	if (equal_sign == NULL)
	{
		ft_strcat(comand[pos], "=' '");
		equal_sign = strchr(comand[pos], '=');
	}
	name = strndup(comand[1], equal_sign - comand[1]);
	name_len = ft_strlen(name);
	while (environ[++i] != NULL)
	{
		if (ft_strncmp(environ[i], name, name_len) == 0
			&& environ[i][name_len] == '=')
			return (i);
	}
	return (-1);
}

void	ft_export(char **comand)
{
	int			i;
	int			pos;
	int			index;
	extern char	**environ;
	static char	*new_env[700];

	pos = 0;
	while (comand[++pos] != NULL)
	{
		index = ft_check_env_var(comand, pos);
		if (index < 0)
		{
			i = -1;
			while (environ[++i] != NULL)
				new_env[i] = environ[i];
			if (index == -1)
				new_env[i] = comand[pos];
			new_env[i + 1] = NULL;
			environ = new_env;
		}
		else
			environ[index] = comand[pos];
	}
}
