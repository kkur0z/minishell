/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 16:20:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/03/17 22:26:03 by lchuang          ###   ########.fr       */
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

void	echo_command(char **args)
{
	int	i;
	int	no_newline;

	i = 1;
	no_newline = 0;
	if (args[i] != NULL && ft_strncmp(args[i], "-n", 2) == 0)
	{
		no_newline = 1;
		i++;
	}
	while (args[i] != NULL)
	{
		if (ft_strncmp(args[i], "$?", 2) == 0)
			printf("%d\n", last_exit_status);
		else
			printf("%s", expand_variable(args[i]));
		if (args[i + 1] != NULL)
			printf(" ");
		i++;
	}
	if (!no_newline)
		printf("\n");
}

int	node_command(char **args, char ***env)
{
	if (ft_strncmp(args[0], "exit", 5) == 0)
		return (1);
	else if (ft_strncmp(args[0], "unset", 5) == 0)
		unset_command(args, env);
	else if (ft_strncmp(args[0], "export", 6) == 0)
		export_command(args, env);
	else if (ft_strncmp(args[0], "cd", 2) == 0)
		cd_command(args);
	else if (ft_strncmp(args[0], "echo", 4) == 0)
		echo_command(args);
	else
		execute_command(args);
	return (0);
}

int	execute_ast(t_ASTNode *ast, char ***env)
{
	if (ast->type == NODE_COMMAND)
	{
		//printf("NODE_COMMAND");
		return (node_command(ast->args, env));
	}
	else if (ast->type == NODE_PIPE)
	{
		//printf("NODE_PIPE");
		execute_pipe(ast, *env);
	}
	else if (ast->type == NODE_SEQUENCE)
	{
		//printf("NODE_SEQUENCE");
		execute_ast(ast->left, env);
		execute_ast(ast->right, env);
	}
	else
	{
		//printf("Unknown AST node type\n");
		return (1);
	}
	return (0);
}


int		last_exit_status = 0;

void	sigint_handler(int signum)
{
	(void)signum;
	printf("\n");
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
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
	signal(SIGINT, sigint_handler);
	signal(SIGQUIT, SIG_IGN);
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
			if (execute_ast(ast, &env) == 1)
				break ;
		}
		printf("\nyou entered:%s\n", input);
		free_tokens(tokens);
		free(input);
	}
	return (0);
}
