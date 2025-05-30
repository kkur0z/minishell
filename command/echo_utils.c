/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 16:18:53 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:33:20 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>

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

static void	process_and_expand_echo_args(char **args, int start_index,
		t_shell_state *shell_state)
{
	int	i;

	i = start_index;
	while (args[i] != NULL)
	{
		if (args[i][0] == '$' && args[i][1] == '{')
		{
			handle_echo_var_expansion(&args[i], shell_state);
		}
		i++;
	}
}

static void	print_final_echo_output(char **args, int start_index,
		bool print_newline)
{
	int	i;

	i = start_index;
	while (args[i] != NULL)
	{
		if (i > start_index)
			ft_putstr_fd(" ", STDOUT_FILENO);
		if (args[i])
			ft_putstr_fd(args[i], STDOUT_FILENO);
		i++;
	}
	if (print_newline)
		ft_putstr_fd("\n", STDOUT_FILENO);
}

void	echo_command(char **args, t_shell_state *shell_state)
{
	bool	print_newline;
	int		arg_start_index;

	arg_start_index = 1;
	print_newline = true;
	if (args[arg_start_index] && ft_strcmp(args[arg_start_index], "-n") == 0)
	{
		print_newline = false;
		arg_start_index++;
	}
	process_and_expand_echo_args(args, arg_start_index, shell_state);
	print_final_echo_output(args, arg_start_index, print_newline);
	shell_state->last_exit_status = 0;
}
