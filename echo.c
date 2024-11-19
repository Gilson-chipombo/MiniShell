/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmalungo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 09:29:50 by fmalungo          #+#    #+#             */
/*   Updated: 2024/11/08 09:29:53 by fmalungo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*echo_quote_checker(char *str)
{
	int		counter;
	char	q;
	char	*tmp;

	counter = 0;
	tmp = str;
	while (*str)
	{
		// write(1, "Cheguei pra valer\n", 19);
		if (*str == '\"' || *str == '\'')
		{
			counter++;
			if (counter % 2 != 0)
				q = *str;
			else if (q != *str)
				return (NULL);
		}
		str++;
	}
	if (counter % 2 != 0 && counter != 0)
		return (NULL);
	return (tmp);
}

void	verify_echo_args(t_shell *data)
{
	(void)data;
}

int	print_var(char *str)
{
	extern char	**environ;
	char		*var;
	int			i;
	int			e;

	var = str;
	if (*var == ' ' || (*var >= 9 && *var <= 13))
	{
		free(var);
		return (0);
	}
	i = 0;
	while ((var[i] != ' ' && !(var[i] >= 9 && var[i] <= 13)) && var[i] != ','
		&& var[i] != '.' && var[i] != '$' && var[i] != '\0')
		i++;
	// printf("VAR iterator: %d\n", i);
	e = -1;
	while (environ[++e])
	{
		if (ft_strncmp(var, environ[e], i) == 0 && environ[e][i] == '=')
			ft_putstr_fd(ft_strchr(environ[e], '=') + 1, 1);
	}
	return (i);
}

void	echo_feat(t_shell *data)
{
	// bool s_quote;
	// bool d_quote;
	bool	n;
	// int	x;
	// s_quote = d_quote = false;

	n = false;
	verify_echo_args(data);
	while (*data->echo_args != '\0')
	{
		if (*data->echo_args == '$')
		{
			data->echo_args += print_var(ft_strdup(ft_strchr(data->echo_args,
							'$') + 1));
		}
		else if (*data->echo_args == '\'' || *data->echo_args == '\"')
			;
		else
			ft_putchar_fd(*data->echo_args, 1);
		data->echo_args++;
	}
	if (!n)
		ft_putchar_fd('\n', 1);
}
