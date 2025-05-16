/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 16:18:53 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/09 16:23:47 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_echo_var_expansion(char **arg_ptr,
		t_shell_state *shell_state)
{
	char	*original_arg;
	char	*end;
	int		var_len;
	char	var_name[256];
	char	*env_val;

	original_arg = *arg_ptr;
	end = ft_strchr(original_arg, '}');
	if (end != NULL && end > original_arg + 2)
	{
		var_len = end - (original_arg + 2);
		if (var_len < 255)
		{
			ft_strncpy(var_name, original_arg + 2, var_len);
			var_name[var_len] = '\0';
			env_val = find_env_var_in_state(shell_state->env, var_name);
			free(original_arg);
			if (env_val)
				*arg_ptr = ft_strdup(env_val);
			else
				*arg_ptr = ft_strdup("");
		}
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

	status_str = ft_itoa(status);
	result = malloc(ft_strlen(src) + 20);
	q = result;
	if (!result || !status_str)
		return (NULL);
	while (*src)
	{
		found = ft_strnstr(src, "$?", ft_strlen(src));
		if (!found)
			break ;
		process_exit_status(&q, &src, status_str, found);
	}
	if (*src)
		ft_strncpy(q, src, ft_strlen(src));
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
