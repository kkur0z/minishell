/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 16:20:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/27 22:28:28 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_ASTNode	*generate_ast(char *input_str, t_Token **tokens_ptr,
		t_shell_state *shell_state)
{
	t_ASTNode	*ast;

	*tokens_ptr = tokenizer(input_str);
	if (!(*tokens_ptr))
	{
		shell_state->last_exit_status = 2;
		return (NULL);
	}
	ast = parse_list(tokens_ptr);
	if (!ast)
	{
		shell_state->last_exit_status = 2;
		return (NULL);
	}
	return (ast);
}

int	init_input(char *input, t_shell_state *shell_state)
{
	t_Token		*tokens;
	t_ASTNode	*ast;
	int			exec_res;

	tokens = NULL;
	add_history(input);
	ast = generate_ast(input, &tokens, shell_state);
	if (!ast)
	{
		if (tokens)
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

static int	handle_input(char *input, t_shell_state *shell_state)
{
	int	res;

	if (!*input)
	{
		free(input);
		return (0);
	}
	res = init_input(input, shell_state);
	if (res == 1)
		return (0);
	else if (res == 2)
		return (1);
	return (0);
}

static int	process_input(t_shell_state *shell_state)
{
	char	*input;

	input = readline("minishell> ");
	if (!input)
	{
		ft_putendl_fd("exit", STDOUT_FILENO);
		return (1);
	}
	if (g_signal_status == SIGINT)
	{
		free(input);
		shell_state->last_exit_status = 130;
		return (0);
	}
	return (handle_input(input, shell_state));
}

int	main(int argc, char **argv, char **envp)
{
	t_shell_state	shell_state;

	shell_state.last_exit_status = 0;
	if (initialize_environment(envp, &shell_state) == 0)
	{
		perror("minishell: environment initialization failed");
		return (1);
	}
	set_signal(argc, argv);
	while (1)
	{
		g_signal_status = INTERACTIVE;
# ifndef READLINE_APPLE
		rl_done = 0;
# endif
		if (process_input(&shell_state))
			break ;
	}
	clear_history();
	free_env_list(shell_state.env_list);
	return (shell_state.last_exit_status);
}
