/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 16:20:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/03/24 16:04:40 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	execute_ast(t_ASTNode *ast, char ***env)
{
	if (ast->type == NODE_COMMAND)
	{
		return (node_command(ast->args, env));
	}
	else if (ast->type == NODE_PIPE)
	{
		execute_pipe(ast, *env);
	}
	else if (ast->type == NODE_SEQUENCE)
	{
		execute_ast(ast->left, env);
		execute_ast(ast->right, env);
	}
	else
	{
		return (1);
	}
	return (0);
}
int		g_last_exit_status = 0;

void	sigint_handler(int signum)
{
	(void)signum;
	printf("\n");
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

int	init_input(char *input, char ***env)
{
	t_Token		*tokens;
	t_ASTNode	*ast;
	int			res;

	res = 0;
	tokens = tokenizer(input);
	if (!tokens)
	{
		printf("Error: Tokenization failed\n");
		free(input);
		res = 1;
	}
	ast = parse_list(&tokens);
	if (!ast)
	{
		printf("Error: Parsing failed\n");
		free_tokens(tokens);
		free(input);
		res = 1;
	}
	if (execute_ast(ast, env) == 1)
		res = 2;
	free_tokens(tokens);
	free(input);
	return (res);
}

void	set_signal(int argc, char **argv)
{
	(void)argv;
	(void)argc;
	signal(SIGINT, sigint_handler);
	signal(SIGQUIT, SIG_IGN);
}

int	main(int argc, char **argv, char **envp)
{
	char	*input;
	char	**env;
	int		res;

	env = duplicate_env(envp);
	set_signal(argv, argc);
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
			res = init_input(input, &env);
			if (res == 1)
				continue ;
			else if (res == 2)
				break ;
		}
	}
	return (0);
}
