/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 02:28:48 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/28 16:52:35 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "expand.h"

void	append_char(char **s, char c)
{
	size_t	size;
	char	*new;

	size = 2;
	if (*s)
		size += ft_strlen(*s);
	new = malloc(size);
	if (!new)
	{
		ft_putstr_fd("malloc", STDERR_FILENO);
		return ;
	}
	if (*s)
		ft_strlcpy(new, *s, size);
	new[size - 2] = c;
	new[size - 1] = '\0';
	if (*s)
		free(*s);
	*s = new;
}

static void	handle_exit_status_expansion(char **dst, char **rest, char *p,
		t_shell_state *shell_state)
{
	char	*value_to_append;
	char	*temp_val_status;

	value_to_append = ft_itoa(shell_state->last_exit_status);
	if (!value_to_append)
	{
		ft_putstr_fd("minishell: error \n", STDERR_FILENO);
		*rest = p + 1;
		return ;
	}
	temp_val_status = value_to_append;
	while (*temp_val_status)
		append_char(dst, *temp_val_status++);
	free(value_to_append);
	*rest = p + 1;
}

static char	*extract_variable_name(char **p_ptr)
{
	char	*name;
	char	*current_p;

	current_p = *p_ptr;
	name = ft_calloc(1, sizeof(char));
	if (!name)
	{
		ft_putstr_fd("minishell: error \n", STDERR_FILENO);
		while (*current_p && (ft_isalnum(*current_p) || *current_p == '_'))
			current_p++;
		*p_ptr = current_p;
		return (NULL);
	}
	if (ft_isalnum(*current_p) || *current_p == '_')
		append_char(&name, *current_p++);
	else
	{
		free(name);
		*p_ptr = current_p;
		return (NULL);
	}
	while (ft_isalnum(*current_p) || *current_p == '_')
		append_char(&name, *current_p++);
	*p_ptr = current_p;
	return (name);
}

static void	append_env_value(char **dst, const char *var_name,
		t_shell_state *shell_state)
{
	t_env_var	*env_node;
	char		*value_from_env;
	char		*temp_val_env;

	if (!var_name)
		return ;
	env_node = find_env_node(shell_state->env_list, (char *)var_name);
	value_from_env = NULL;
	if (env_node)
		value_from_env = env_node->value;
	if (value_from_env)
	{
		temp_val_env = value_from_env;
		while (*temp_val_env)
			append_char(dst, *temp_val_env++);
	}
}

void	expand_variable_str(char **dst, char **rest, char *p,
		t_shell_state *shell_state)
{
	char	*var_name;

	p++;
	if (*p == '?')
	{
		handle_exit_status_expansion(dst, rest, p, shell_state);
		return ;
	}
	if (*p == '$')
	{
		*rest = p + 1;
		return ;
	}
	var_name = extract_variable_name(&p);
	append_env_value(dst, var_name, shell_state);
	if (var_name)
		free(var_name);
	*rest = p;
}
