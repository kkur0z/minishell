/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_add.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 01:09:16 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:21:52 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	*calculate_new_value_for_existing(t_env_var *env_node,
		const char *value_str, bool is_append_mode)
{
	char	*new_value_calc;

	new_value_calc = NULL;
	if (is_append_mode)
	{
		if (value_str)
		{
			if (env_node->value)
				new_value_calc = ft_strjoin(env_node->value, value_str);
			else
				new_value_calc = ft_strdup(value_str);
		}
		else
		{
			if (env_node->value)
				new_value_calc = ft_strdup(env_node->value);
			else
				new_value_calc = ft_strdup("");
		}
	}
	else if (value_str)
	{
		new_value_calc = ft_strdup(value_str);
	}
	return (new_value_calc);
}

static int	update_env(t_env_var *env_node, const char *value_str,
		bool force_export, bool is_append_mode)
{
	char	*final_new_value;

	final_new_value = calculate_new_value_for_existing(env_node, value_str,
			is_append_mode);
	if (!final_new_value && (is_append_mode || value_str))
	{
		return (0);
	}
	free(env_node->value);
	env_node->value = final_new_value;
	if (force_export)
		env_node->exported = true;
	return (1);
}

static int	create_env(char *key, const char *value_str,
		t_shell_state *shell_state, bool force_export)
{
	char		*initial_value_copy;
	t_env_var	*new_node_obj;

	if (value_str)
		initial_value_copy = ft_strdup(value_str);
	else
		initial_value_copy = NULL;
	if (value_str && !initial_value_copy)
		return (0);
	new_node_obj = new_env_node(key, initial_value_copy, force_export);
	free(initial_value_copy);
	if (!new_node_obj)
		return (0);
	add_env_node_to_list(&(shell_state->env_list), new_node_obj);
	return (1);
}

static void	parse_env_set_mode(t_env_set_mode mode, bool *is_append,
		bool *force_export)
{
	if (mode == ENV_MODE_APPEND || mode == ENV_MODE_APPEND_EXPORT)
		*is_append = true;
	else
		*is_append = false;
	if (mode == ENV_MODE_EXPORT || mode == ENV_MODE_APPEND_EXPORT)
		*force_export = true;
	else
		*force_export = false;
}

int	set_env_var(const char *raw_key, const char *value_str,
		t_shell_state *shell_state, t_env_set_mode mode)
{
	t_env_var	*env_node;
	char		*current_key;
	int			result;
	bool		is_append;
	bool		force_export;

	if (!raw_key || !shell_state)
		return (0);
	parse_env_set_mode(mode, &is_append, &force_export);
	current_key = ft_strdup(raw_key);
	if (!current_key)
		return (0);
	env_node = find_env_node(shell_state->env_list, current_key);
	if (env_node)
	{
		free(current_key);
		result = update_env(env_node, value_str, force_export, is_append);
	}
	else
	{
		result = create_env(current_key, value_str, shell_state, force_export);
		free(current_key);
	}
	return (result);
}
