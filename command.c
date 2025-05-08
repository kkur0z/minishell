/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 10:48:59 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/08 13:33:48 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_split(char **array_string)
{
	int	i;

	if (!array_string)
		return ;
	i = 0;
	while (array_string[i])
	{
		free(array_string[i]);
		i++;
	}
	free(array_string);
}

void	cd_command(char **args, t_shell_state *shell_state)
{
	const char	*path_to_cd;
	char		*current_pwd_value;
	char		new_pwd_buffer[4096];
	int			print_path_after_success;

	print_path_after_success = 0;
	current_pwd_value = find_env_var_in_state(shell_state->env, "PWD");
	if (!args[1] || (args[1] && ft_strncmp(args[1], "~", 1) == 0))
	{
		path_to_cd = find_env_var_in_state(shell_state->env, "HOME");
		if (!path_to_cd)
		{
			ft_putstr_fd("minishell: cd: HOME not set\n", STDERR_FILENO);
			shell_state->last_exit_status = 1;
			return ;
		}
	}
	else if (args[1] && ft_strncmp(args[1], "-", 1) == 0)
	{
		path_to_cd = find_env_var_in_state(shell_state->env, "OLDPWD");
		if (!path_to_cd)
		{
			ft_putstr_fd("minishell: cd: OLDPWD not set\n", STDERR_FILENO);
			shell_state->last_exit_status = 1;
			return ;
		}
		print_path_after_success = 1;
	}
	else
	{
		path_to_cd = args[1];
	}
	if (chdir(path_to_cd) != 0)
	{
		ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
		ft_putstr_fd((char *)path_to_cd, STDERR_FILENO);
		ft_putstr_fd(": ", STDERR_FILENO);
		ft_putendl_fd(strerror(errno), STDERR_FILENO);
		shell_state->last_exit_status = 1;
	}
	else
	{
		if (getcwd(new_pwd_buffer, sizeof(new_pwd_buffer)) != NULL)
		{
			set_env_var("OLDPWD", current_pwd_value, shell_state);
			set_env_var("PWD", new_pwd_buffer, shell_state);
			shell_state->last_exit_status = 0;
			if (print_path_after_success)
			{
				ft_putendl_fd(new_pwd_buffer, STDOUT_FILENO);
			}
		}
		else
		{
			ft_putstr_fd("minishell: cd: error retrieving current directory: getcwd: ",
				STDERR_FILENO);
			ft_putendl_fd(strerror(errno), STDERR_FILENO);
			shell_state->last_exit_status = 1;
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
	int		i;
	char	*end;
	int		var_len;
	char	var_name[256];
	char	*env_val;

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
			end = ft_strchr(args[i], '}');
			if (end != NULL && end > args[i] + 2)
			{
				var_len = end - (args[i] + 2);
				if (var_len < 255)
				{
					ft_strncpy(var_name, args[i] + 2, var_len);
					var_name[var_len] = '\0';
					env_val = find_env_var_in_state(shell_state->env, var_name);
					free(args[i]);
					if (env_val)
						args[i] = ft_strdup(env_val);
					else
						args[i] = ft_strdup("");
				}
			}
		}
		i++;
	}
	execute_command(args, shell_state);
}

static int	ft_str_is_numeric(const char *str)
{
	if (!str || !*str)
		return (0);
	if (*str == '+' || *str == '-')
		str++;
	if (!*str)
		return (0);
	while (*str)
	{
		if (!ft_isdigit(*str))
			return (0);
		str++;
	}
	return (1);
}

int	exit_command(char **args, t_shell_state *shell_state)
{
	ft_putendl_fd("exit", STDERR_FILENO);
	if (!args[1])
		return (-1);
	else
	{
		if (!ft_str_is_numeric(args[1]))
		{
			ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
			ft_putstr_fd(args[1], STDERR_FILENO);
			ft_putendl_fd(": numeric argument required", STDERR_FILENO);
			shell_state->last_exit_status = 255;
			return (-1);
		}
		if (args[2])
		{
			ft_putendl_fd("minishell: exit: too many arguments", STDERR_FILENO);
			shell_state->last_exit_status = 1;
			return (0);
		}
		shell_state->last_exit_status = ft_atoi(args[1]);
		return (-1);
	}
}

static int	try_handle_env_assignment(t_ASTNode *cmd,
		t_shell_state *shell_state)
{
	char	*first_arg;
	char	*eq_ptr;
	char	*key;
	char	*value;
	int		key_len;
	int		var_idx;
	int		set_result;

	if (!cmd || !cmd->args || !cmd->args[0])
		return (-1);
	first_arg = cmd->args[0];
	if (cmd->args[1] != NULL)
		return (-1);
	eq_ptr = ft_strchr(first_arg, '=');
	if (eq_ptr == NULL || eq_ptr == first_arg)
		return (-1);
	key = ft_substr(first_arg, 0, eq_ptr - first_arg);
	if (!key)
	{
		shell_state->last_exit_status = 1;
		return (1);
	}
	value = ft_strdup(eq_ptr + 1);
	if (!value)
	{
		free(key);
		shell_state->last_exit_status = 1;
		return (1);
	}
	key_len = ft_strlen(key);
	var_idx = find_env_var_index(shell_state->env, key, key_len);
	if (shell_state->env && shell_state->env[var_idx] != NULL
		&& ft_strncmp(shell_state->env[var_idx], key, key_len) == 0
		&& shell_state->env[var_idx][key_len] == '=')
	{
		set_result = set_env_var(key, value, shell_state);
		if (set_result == 1)
			shell_state->last_exit_status = 0;
		else
			shell_state->last_exit_status = 1;
		free(key);
		free(value);
		return (shell_state->last_exit_status);
	}
	else
	{
		free(key);
		free(value);
		return (-1);
	}
}

int	node_command(t_ASTNode *cmd, t_shell_state *shell_state)
{
	char	**args;
	int		node_res;
	int		assignment_handler_res;

	args = cmd->args;
	if (!args || !args[0])
		return (0);
	assignment_handler_res = try_handle_env_assignment(cmd, shell_state);
	if (assignment_handler_res >= 0)
		node_res = assignment_handler_res;
	else
	{
		node_res = 0;
		if (ft_strncmp(args[0], "exit", 5) == 0)
			node_res = exit_command(args, shell_state);
		else if (ft_strncmp(args[0], "unset", 6) == 0)
			unset_command(args, shell_state);
		else if (ft_strncmp(args[0], "export", 7) == 0)
			export_command(args, shell_state);
		else if (ft_strncmp(args[0], "env", 4) == 0)
			export_command(args, shell_state);
		else if (ft_strncmp(args[0], "cd", 3) == 0)
			cd_command(args, shell_state);
		else if (ft_strncmp(args[0], "echo", 5) == 0)
			echo_command(args, shell_state);
		else
			execute_command(args, shell_state);
	}
	if (node_res != -1)
		reset_redirects(cmd, shell_state);
	return (node_res);
}
