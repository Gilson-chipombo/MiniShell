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
	extern char **environ;
	int	j;

	j = 0;
	while(environ[j] != NULL)
		printf("%s\n",environ[j++]);
}

void	show_export(void)
{
	extern char **environ;
	int	j;

	j = 0;
	while(environ[j] != NULL)
		printf("declare -x %s\n",environ[j++]);
}

int	ft_check_env_var(char **comand)
{
	int		i;
	int		name_len;
	char	*equal_sign;
	char	*name;
	//char	*value;
	extern char **environ;


	i = -1;
	equal_sign = strchr(comand[1], '=');
	if (equal_sign == NULL)
		return (-2);
	name = strndup(comand[1], equal_sign - comand[1]);
	//value = strdup(equal_sign + 1);
	name_len = strlen(name);

	while(comand[++i] != NULL)
	{
		printf("entrei\n");
		if (strncmp(environ[i], name, name_len) == 0 && environ[i][name_len] == '='){
			printf("\n\n\n\n\n position %d", i);
			exit(1);
			return (i);
		}
	}
	return (-1);
	
}

void	ft_export(char **comand)
{
	int	i;
	int	index;
	extern char **environ;
	static char *new_env[700];
	
	index = ft_check_env_var(comand);
	if (index == -1)
	{
		i = -1;
		while(environ[++i] != NULL)
			new_env[i] = environ[i];
		new_env[i] = comand[1];
		new_env[i + 1] = NULL;
		environ = new_env;
	}else
		environ[index] = comand[1];
	i = -1;
	while (comand[++i] != NULL) ;
	if (i == 1)
		show_export();
}
/*


while (comand[++i] != NULL) ;
	if (i != 2){
		printf("sintaxe error");
		return ;
	}
	char *equal_sign = strchr(comand[1], '=');
	if (equal_sign == NULL)
	{
		printf("Formato invalido\n");
		return;
	}
	//char *name = strndup(comand[1], equal_sign - comand[1]);
	//char *value = strdup(equal_sign + 1);
	*/





































