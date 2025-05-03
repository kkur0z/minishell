/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 10:48:59 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/03 23:03:17 by lchuang          ###   ########.fr       */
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

	if (!args[1])
	{
		dir = getenv("HOME");
		if (!dir)
		{
			perror("minishell: cd: HOME not set");
			shell_state->last_exit_status = 1;
			return ;
		}
	}
	else
		dir = args[1];
	if (chdir(dir) != 0)
	{
		perror("minishell:cd");
		shell_state->last_exit_status = 1;
		return ;
	}
	else
		shell_state->last_exit_status = 0;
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
					env_val = getenv(var_name);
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

int	node_command(t_ASTNode *cmd, char ***env, t_shell_state *shell_state)
{
	char	**args;

	args = cmd->args;
	if (ft_strncmp(args[0], "exit", 5) == 0)
		return (1);
	else if (ft_strncmp(args[0], "unset", 5) == 0)
		unset_command(args, env, shell_state);
	else if (ft_strncmp(args[0], "export", 6) == 0)
		export_command(args, env, shell_state);
	else if (ft_strncmp(args[0], "cd", 2) == 0)
		cd_command(args, shell_state);
	else if (ft_strncmp(args[0], "echo", 4) == 0)
		echo_command(args, shell_state);
	else
		execute_command(args, shell_state);
	reset_redirects(cmd);
	return (0);
}
