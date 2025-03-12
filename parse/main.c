#include "parser.h"

int	main(void)
{
	char		*line;
	t_Token		*tokens;
	t_ASTNode	*ast;

	while (1)
	{
		line = readline("minishell> ");
		if (!line)
		{ // Handle Ctrl+D (EOF)
			printf("\nexit\n");
			break ;
		}
		if (*line) // Add non-empty input to history
			add_history(line);
		// Tokenize the input
		tokens = tokenizer(line);
		if (!tokens)
		{
			printf("Error: Tokenization failed\n");
			free(line);
			continue ;
		}
		// printf("token->word: %s\n", tokens->word);
		// Show tokens
		show_tokens(tokens);
		printf("\n\n\n");
		// Parse tokens into AST
		ast = parse_pipeline(&tokens);
		if (!ast)
		{
			printf("Error: Parsing failed\n");
			free_tokens(tokens);
			free(line);
			continue ;
		}
		// Print the AST for debugging
		printf("=== Syntax Tree ===\n");
		print_ast(ast, 0);
		// print_node(ast);
		printf("===================\n");
		// // Execute the AST
		// execute_ast(ast);
		// Free memory
		free_tokens(tokens);
		free(line);
	}
	return (0);
}
