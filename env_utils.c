/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 16:48:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/27 21:31:31 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**realloc_env(char **env, int new_size)
{
	char	**new_env;
	int		i;
	int		env_size;

	env_size = 0;
	while (env[env_size])
		env_size++;
	new_env = malloc((sizeof(char *) * (new_size + 1)));
	if (!new_env)
		return (NULL);
	i = 0;
	while (env[i] && i < env_size)
	{
		new_env[i] = ft_strdup(env[i]);
		i++;
	}
	while (i < new_size)
	{
		new_env[i] = NULL;
		i++;
	}
	new_env[i] = NULL;
	free_env(env);
	return (new_env);
}

char	**duplicate_env(char **envp)
{
	char	**new_env;
	int		len;
	int		i;

	len = 0;
	while (envp[len])
		len++;
	new_env = malloc(sizeof(char *) * (len + 1));
	if (!new_env)
		return (NULL);
	i = 0;
	while (i < len)
	{
		new_env[i] = ft_strdup(envp[i]);
		if (!new_env[i])
		{
			while (i-- && i > 0)
				free(new_env[i]);
			free(new_env);
			return (NULL);
		}
		i++;
	}
	new_env[i] = NULL;
	return (new_env);
}

char	*find_env_var_in_state(char **env_list, const char *var_name)
{
	size_t	var_name_len;
	int		i;

	if (!env_list || !var_name)
	{
		return (NULL);
	}
	var_name_len = ft_strlen(var_name);
	if (var_name_len == 0)
	{
		return (NULL);
	}
	i = 0;
	while (env_list[i] != NULL)
	{
		if (ft_strncmp(env_list[i], var_name, var_name_len) == 0
			&& env_list[i][var_name_len] == '=')
		{
			return (env_list[i] + var_name_len + 1);
		}
		i++;
	}
	return (NULL);
}

void	print_env(char **env)
{
	int	i;

	if (!env)
		return ;
	i = 0;
	while (env[i])
	{
		printf("%s\n", env[i]);
		i++;
	}
}

int	update_existing_var(char **env, const char *key, const char *val_str,
		bool is_append)
{
	char	*current_env_str;
	char	*full_entry;

	current_env_str = *env;
	if (is_append)
	{
		full_entry = prepare_appended_value_entry(current_env_str, key,
				val_str);
		if (full_entry == NULL && val_str == NULL)
			return (1);
	}
	else
		full_entry = prepare_set_value_entry(key, val_str);
	if (!full_entry)
		return (0);
	free(*env);
	*env = full_entry;
	return (1);
}
