/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 16:18:53 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/28 17:53:23 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool	extract_and_validate_var(char *arg, char *var_name_buf, int buf_len,
		char **suffix_ptr)
{
	char	*end_brace;
	int		var_len;

	*suffix_ptr = NULL;
	if (!(arg[0] == '$' && arg[1] == '{'))
		return (false);
	end_brace = ft_strchr(arg, '}');
	if (!end_brace || end_brace <= arg + 2)
		return (false);
	var_len = end_brace - (arg + 2);
	if (var_len <= 0 || var_len >= buf_len)
		return (false);
	ft_strncpy(var_name_buf, arg + 2, var_len);
	var_name_buf[var_len] = '\0';
	*suffix_ptr = end_brace + 1;
	return (true);
}

static void	handle_echo_var_expansion(char **arg_ptr,
		t_shell_state *shell_state)
{
	char	*original_arg;
	char	*suffix;
	char	*value_str;
	char	*expanded_arg;
	char	var_name[256];

	original_arg = *arg_ptr;
	if (extract_and_validate_var(original_arg, var_name, sizeof(var_name),
			&suffix))
	{
		value_str = get_replacement_value(var_name, shell_state);
		expanded_arg = NULL;
		if (value_str != NULL)
			expanded_arg = ft_strjoin(value_str, suffix);
		else
			expanded_arg = ft_strdup(suffix);
		free(original_arg);
		if (expanded_arg)
			*arg_ptr = expanded_arg;
		else
			*arg_ptr = ft_strdup("");
	}
}

static void	process_exit_status(char **q, const char **src, char *status_str,
		char *found)
{
	size_t	len;

	len = found - *src;
	ft_memcpy(*q, *src, len + 1);
	*q += len;
	ft_memcpy(*q, status_str, ft_strlen(status_str) + 1);
	*q += ft_strlen(status_str);
	*src = found + 2;
}

char	*replace_exit_status(const char *src, int status)
{
	char	*status_str;
	char	*result;
	char	*q;
	char	*found;
	int		all_size;

	status_str = ft_itoa(status);
	all_size = ft_strlen(src);
	result = malloc(ft_strlen(src) + 20);
	if (!result || !status_str)
		return (NULL);
	q = result;
	while (*src)
	{
		found = ft_strnstr(src, "$?", ft_strlen(src));
		if (!found)
			break ;
		process_exit_status(&q, &src, status_str, found);
	}
	if (*src)
		ft_strncpy(q, src, (all_size - 2 + ft_strlen(status_str)));
	free(status_str);
	return (result);
}

void	echo_command(char **args, t_shell_state *shell_state)
{
	int	i;

	i = 1;
	while (args[i] != NULL)
	{
		if (ft_strnstr(args[i], "$?", ft_strlen(args[i])) != NULL)
		{
			args[i] = replace_exit_status(args[i],
					shell_state->last_exit_status);
		}
		else if (args[i][0] == '$' && args[i][1] == '{')
		{
			handle_echo_var_expansion(&args[i], shell_state);
		}
		i++;
	}
	execute_command(args, shell_state);
}
