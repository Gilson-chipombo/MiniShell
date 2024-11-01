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

void	export(char *var, char **env)
{
	char *equal_sign = strchr(var, '=');
	if (equal_sign == NULL)
	{
		printf("Formato invalido");
		return;
	}
	
	char *name = strndup(var, equal_sign - var);
	char *value = strdup(equal_sign + 1);

	for (int i = 0; env[i] != NULL; i++)
	{
		if (strncmp(env[i], name, strlen(name)) == 0 && env[i][strlen(name)] == '=')
		{
			free(env[i]);
			printf("%s=%s", name, value);
			free(name);
			free(value);
			return ;
		}
	}
	
	int env_size = 0;
	while (env[env_size] != NULL) env_size++;
	env = realloc(env, sizeof(char *) * (env_size + 2));
	printf("%s=%s", name, value);
	env[env_size + 1] = NULL;
	
	free(name);
	free(value);
}

void	ft_export(char **comand, char **env)
{
	(void)env;
	//check sintaxe export variavel
	int  i = -1;
	
	while (comand[++i] != NULL) ;
	if (i != 2)
		printf("Formato invalido");
}
/*


int main()
{
	const char *str = "export variavel=valor";
    	const char *word = "export";

    	char *result = strstr(str, word);
    	if (result != NULL)
     		printf("Palavra encontrada: %s\n", result);
    	else 
        	printf("Palavra não encontrada\n");
    	return 0;
}*/








































