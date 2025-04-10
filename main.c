/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 16:20:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/04/10 17:30:50 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	execute_ast(t_ASTNode *ast, char ***env)
{
	if (ast->type == NODE_COMMAND && redirects(ast) == 0)
	{
		// if (redirects(ast) == 0)
		return (node_command(ast, env));
	}
	else if (ast->type == NODE_PIPE)
	{
		return execute_pipe(ast, *env);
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

	add_history(input);
	tokens = tokenizer(input);
	if (!tokens)
	{
		// printf("Error: Tokenization failed\n");
		free(input);
		return (1);
	}
	ast = parse_list(&tokens);
	if (!ast)
	{
		// printf("Error: Parsing failed\n");
		free_tokens(tokens);
		free(input);
		return (1);
	}
	if (execute_ast(ast, env) == 1)
		return (2);
	free_tokens(tokens);
	free(input);
	return (0);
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
	set_signal(argc, argv);
	while (1)
	{
		input = readline("minishell> ");
		if (!input)
		{
			printf("exit\n");
			break ;
		}
		if (*input)
		{
			res = init_input(input, &env);
			if (res == 1)
				continue ;
			else if (res == 2)
				break ;
		}
	}
	free_env(env);
	return (0);
}
