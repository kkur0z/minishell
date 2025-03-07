/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 16:20:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/03/07 17:35:35 by lchuang          ###   ########.fr       */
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

// int	check_command(char *input, char ***env)
// {
// 	char		*key;
// 	char		*value;
// 	char		**args;
// 	char		*input;
// 	char		**env;
// 	t_Token		*tokens;
// 	t_ASTNode	*ast;

// 	args = split_input(input, ' ');
// 	if (args && args[0])
// 	{
// 		if (ft_strncmp(input, "exit", 4) == 0)
// 		{
// 			free_split(args);
// 			return (1);
// 		}
// 		if (ft_strchr(input, '|') != 0 || ft_strchr(input, '&') != 0)
// 			parse_command_old(input, *env);
// 		else if (ft_strncmp(args[0], "unset", 5) == 0)
// 			unset_command(args, env);
// 		else if (ft_strncmp(args[0], "export", 6) == 0)
// 		{
// 			if (!args[1])
// 				print_env(*env);
// 			else if (parse_export(args[1], &key, &value))
// 			{
// 				set_env_var(env, key, args[1]);
// 				printf("Key: %s, Value: %s\n", key, value);
// 				free(key);
// 				free(value);
// 			}
// 			else
// 				printf("Invalid export format\n");
// 		}
// 		else if (ft_strncmp(args[0], "cd", 2) == 0)
// 			cd_command(args);
// 		else
// 			execute_command(args);
// 	}
// 	free_split(args);
// 	return (0);
// }

int	node_command(char **args, char ***env)
{
	char	*key;
	char	*value;

	if (ft_strncmp(args[0], "exit", 5) == 0)
		return (1);
	else if (ft_strncmp(args[0], "unset", 5) == 0)
		unset_command(args, env);
	else if (ft_strncmp(args[0], "export", 6) == 0)
	{
		if (!args[1])
			print_env(*env);
		else if (parse_export(args[1], &key, &value))
		{
			set_env_var(env, key, args[1]);
			free(key);
			free(value);
		}
		else
			printf("Invalid export format\n");
	}
	else if (ft_strncmp(args[0], "cd", 2) == 0)
		cd_command(args);
	else
		execute_command(args);
	return (0);
}

int	execute_ast(t_ASTNode ast, char ***env)
{
	(void)env;
	if (ast.type == NODE_COMMAND)
	{
		printf("NODE_COMMAND");
		return (node_command(ast.args, env));
	}
	else if (ast.type == NODE_PIPE)
	{
		printf("NODE_PIPE");
	}
	else if (ast.type == NODE_SEQUENCE)
	{
		printf("NODE_SEQUENCE");
	}
	else
	{
		printf("Unknown AST node type\n");
		return (1);
	}
	return (0);
}

int	main(int argc, char **argv, char **envp)
{
	char		*input;
	char		**env;
	t_Token		*tokens;
	t_ASTNode	*ast;

	(void)argv;
	(void)argc;
	env = duplicate_env(envp);
	while (1)
	{
		input = readline("minishell>");
		if (!input)
		{
			printf("exit\n");
			break ;
		}
		if (*input)
		{
			add_history(input);
			tokens = tokenizer(input);
			if (!tokens)
			{
				printf("Error: Tokenization failed\n");
				free(input);
				continue ;
			}
			ast = parse_list(&tokens);
			if (!ast)
			{
				printf("Error: Parsing failed\n");
				free_tokens(tokens);
				free(input);
				continue ;
			}
			if (execute_ast(*ast, &env) == 1)
				break ;
		}
		printf("\nyou entered:%s\n", input);
		free_tokens(tokens);
		free(input);
	}
	return (0);
}
