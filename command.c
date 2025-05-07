/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 10:48:59 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/07 08:48:54 by lchuang          ###   ########.fr       */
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
	const char	*dir;
	char		*old_pwd_val;
	char		current_path[4096];

	if (!args[1])
	{
		dir = find_env_var_in_state(shell_state->env, "HOME");
		if (!dir)
		{
			perror("minishell: cd: HOME not set");
			shell_state->last_exit_status = 1;
			return ;
		}
	}
	else
		dir = args[1];
	old_pwd_val = find_env_var_in_state(shell_state->env, "PWD");
	if (chdir(dir) != 0)
	{
		perror("minishell:cd");
		shell_state->last_exit_status = 1;
	}
	else
	{
		if (getcwd(current_path, sizeof(current_path)) != NULL)
		{
			if (old_pwd_val)
				set_env_var("OLDPWD", old_pwd_val, shell_state);
			set_env_var("PWD", current_path, shell_state);
			shell_state->last_exit_status = 0;
		}
		else
		{
			perror("minishell:cd: getcwd failed");
			shell_state->last_exit_status = 1;
		}
	}
}

static void	process_exit_status(char **q, const char **src, char *status_str,
		char *found)
{
	size_t	len;

	len = found - *src;
	ft_memcpy(*q, *src, len);
	*q += len;
	ft_memcpy(*q, status_str, ft_strlen(status_str));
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
			end = strchr(args[i], '}');
			if (end != NULL && end > args[i] + 2)
			{
				var_len = end - (args[i] + 2);
				if (var_len < 255)
				{
					strncpy(var_name, args[i] + 2, var_len);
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
			shell_state->last_exit_status = 2;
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

int	node_command(t_ASTNode *cmd, t_shell_state *shell_state)
{
	char	**args;
	int		node_res;

	args = cmd->args;
	node_res = 0;
	if (!args || !args[0])
		return (0);
	if (ft_strncmp(args[0], "exit", 5) == 0)
		node_res = exit_command(args, shell_state);
	else if (ft_strncmp(args[0], "unset", 6) == 0)
		unset_command(args, shell_state);
	else if (ft_strncmp(args[0], "export", 7) == 0)
		export_command(args, shell_state);
	else if (ft_strncmp(args[0], "cd", 3) == 0)
		cd_command(args, shell_state);
	else if (ft_strncmp(args[0], "echo", 5) == 0)
		echo_command(args, shell_state);
	else
		execute_command(args, shell_state);
	if (node_res != -1)
		reset_redirects(cmd, shell_state);
	return (node_res);
}
