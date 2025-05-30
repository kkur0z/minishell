/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 11:36:00 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:21:56 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static t_env_var	*create_kv_node(char *env_entry, char *eq_ptr)
{
	char		*key;
	char		*value;
	t_env_var	*new_node;

	key = ft_substr(env_entry, 0, eq_ptr - env_entry);
	value = ft_strdup(eq_ptr + 1);
	if (!key || !value)
	{
		free(key);
		free(value);
		return (NULL);
	}
	new_node = new_env_node(key, value, true);
	free(key);
	free(value);
	return (new_node);
}

static int	process_envp_entry(char *env_entry, t_shell_state *shell_state)
{
	char		*eq_ptr;
	t_env_var	*new_node;
	char		*key_str_only;

	eq_ptr = ft_strchr(env_entry, '=');
	if (eq_ptr)
		new_node = create_kv_node(env_entry, eq_ptr);
	else
	{
		key_str_only = ft_strdup(env_entry);
		if (!key_str_only)
			return (0);
		new_node = new_env_node(key_str_only, NULL, true);
		free(key_str_only);
	}
	if (!new_node)
		return (0);
	add_env_node_to_list(&(shell_state->env_list), new_node);
	return (1);
}

static int	calculate_new_shlvl_value(t_shell_state *shell_state)
{
	t_env_var	*shlvl_node;
	int			shlvl_val_int;
	int			current_val_int;

	shlvl_node = find_env_node(shell_state->env_list, "SHLVL");
	shlvl_val_int = 0;
	if (shlvl_node && shlvl_node->value)
	{
		current_val_int = ft_atoi(shlvl_node->value);
		if (current_val_int >= 0)
			shlvl_val_int = current_val_int;
	}
	shlvl_val_int++;
	if (shlvl_val_int <= 0 || shlvl_val_int > 999)
		shlvl_val_int = 1;
	return (shlvl_val_int);
}

static void	update_shlvl(t_shell_state *shell_state)
{
	char	*new_shlvl_val_str;
	int		shlvl_val_int;

	shlvl_val_int = calculate_new_shlvl_value(shell_state);
	new_shlvl_val_str = ft_itoa(shlvl_val_int);
	if (!new_shlvl_val_str)
	{
		set_env_var("SHLVL", "1", shell_state, ENV_MODE_EXPORT);
	}
	else
	{
		set_env_var("SHLVL", new_shlvl_val_str, shell_state, ENV_MODE_EXPORT);
		free(new_shlvl_val_str);
	}
}

int	initialize_environment(char **envp, t_shell_state *shell_state)
{
	int	i;

	shell_state->env_list = NULL;
	i = 0;
	while (envp && envp[i])
	{
		if (!process_envp_entry(envp[i], shell_state))
		{
			free_env_list(shell_state->env_list);
			shell_state->env_list = NULL;
			return (0);
		}
		i++;
	}
	update_shlvl(shell_state);
	return (1);
}
