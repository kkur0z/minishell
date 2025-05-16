/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 16:20:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/16 13:34:12 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	execute_ast(t_ASTNode *ast, t_shell_state *shell_state)
{
	int	res;

	if (!ast)
		return (0);
	if (ast->type == NODE_COMMAND)
	{
		if (redirects(ast, shell_state) == 0)
		{
			res = node_command(ast, shell_state);
			if (res == -1)
				return (-1);
			return (0);
		}
		else
		{
			reset_redirects(ast, shell_state);
			return (0);
		}
	}
	else if (ast->type == NODE_PIPE)
	{
		execute_pipe(ast, shell_state);
		return (0);
	}
	else if (ast->type == NODE_SEQUENCE)
	{
		res = execute_ast(ast->left, shell_state);
		if (res == -1)
			return (-1);
		res = execute_ast(ast->right, shell_state);
		if (res == -1)
			return (-1);
		return (0);
	}
	return (0);
}

// void	sigint_handler(int signum)
// {
// 	(void)signum;
// 	printf("\n");
// 	rl_on_new_line();
// 	rl_replace_line("", 0);
// 	rl_redisplay();
// }

int	init_input(char *input, t_shell_state *shell_state)
{
	t_Token		*tokens;
	t_ASTNode	*ast;
	int			exec_res;

	add_history(input);
	tokens = tokenizer(input);
	if (!tokens)
	{
		free(input);
		shell_state->last_exit_status = 2;
		return (1);
	}
	ast = parse_list(&tokens);
	if (!ast)
	{
		free_tokens(tokens);
		free(input);
		return (1);
	}
	expand(ast, shell_state);
	exec_res = execute_ast(ast, shell_state);
	free_ast(&ast);
	free_tokens(tokens);
	free(input);
	if (exec_res == -1)
		return (2);
	return (0);
}

// void	set_signal(int argc, char **argv)
// {
// 	(void)argv;
// 	(void)argc;
// 	signal(SIGINT, sigint_handler);
// 	signal(SIGQUIT, SIG_IGN);
// }

int	main(int argc, char **argv, char **envp)
{
	char			*input;
	int				res;
	t_shell_state	shell_state;
	extern int		rl_done;

	shell_state.last_exit_status = 0;
	shell_state.env = duplicate_env(envp);
	if (!shell_state.env && envp && *envp)
	{
		perror("minishell: environment duplication failed");
		return (1);
	}
	set_signal(argc, argv);

	while (1)
	{
		g_signal_status = INTERACTIVE;
		rl_done = 0;
		input = readline("minishell> ");
		if (!input)
		{
			ft_putendl_fd("exit", STDOUT_FILENO);
			break ;
		}
		if (g_signal_status == SIGINT)
		{
			free(input);
			shell_state.last_exit_status = 130;
			// g_signal_status = INTERACTIVE;
			continue ;
		}
		if (*input)
		{
			res = init_input(input, &shell_state);
			if (res == 1)
				continue ;
			else if (res == 2)
				break ;
		}
		else
			free(input);
	}
	rl_clear_history();
	free_env(shell_state.env);
	return (shell_state.last_exit_status);
}

