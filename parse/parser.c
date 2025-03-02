/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 10:10:05 by kkurose           #+#    #+#             */
/*   Updated: 2025/03/02 12:21:20 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

t_ASTNode *new_ast_node(t_NodeType type, char **args, char *filename, int redirect_type) {
	t_ASTNode *node = (t_ASTNode *)malloc(sizeof(t_ASTNode));
	if (!node) {
		perror("malloc failed");
		exit(EXIT_FAILURE);
	}
	node->type = type;
	node->args = args;
	node->filename = filename;
	node->redirect_type = redirect_type;
	node->left = NULL;
	node->right = NULL;
	return node;
}

t_ASTNode *parse_command(t_Token **token) {
	if (!token || !*token || (*token)->kind != TK_WORD)
		return NULL;

	size_t	count = count_tokens(*token);
	printf("count_tokens: %zu\n", count);
	char **args = malloc(sizeof(char *) * (count + 1));
	int i = 0;
	while (*token && (*token)->kind == TK_WORD) {
		args[i++] = strdup((*token)->word);
		*token = (*token)->next;
	}
	args[i] = NULL;

	return new_ast_node(NODE_COMMAND, args, NULL, 0);
}

// t_ASTNode *parse_redirection(t_Token **token)
// {
//     t_ASTNode *command = parse_command(token);
//     if (!command)
//         return NULL;

//     while (*token && (*token)->kind == TK_OPERATOR)
//     {
//         int redir_type = 0;
//         if (strcmp((*token)->word, ">") == 0)
//             redir_type = 1;
//         else if (strcmp((*token)->word, ">>") == 0)
//             redir_type = 2;
//         else if (strcmp((*token)->word, "<") == 0)
//             redir_type = 3;
//         else
//             break;

//         *token = (*token)->next;
//         if (!*token || (*token)->kind != TK_WORD)
//         {
//             fprintf(stderr, "Syntax error: expected filename after redirection\n");
//             return command;
//         }

//         t_ASTNode *redir_node = new_ast_node(NODE_REDIRECT, NULL, strdup((*token)->word), redir_type);
//         *token = (*token)->next;
//         redir_node->left = command;
//         command = redir_node;
//     }

//     return command;
// }

t_ASTNode	*parse_pipeline(t_Token **token)
{
	t_ASTNode	*left = parse_command(token);
	if (!left)
		return NULL;

	while (*token && (*token)->kind == TK_OPERATOR && strcmp((*token)->word, "|") == 0)
	{
		*token = (*token)->next;
		t_ASTNode	*right = parse_command(token);
		if (!right)
		{
			fprintf(stderr, "Syntax error: expected command after pipe\n");
			return left;	
		}
		// Create a PIPE node
		t_ASTNode	*pipe_node;

		pipe_node = new_ast_node(NODE_PIPE, NULL, NULL, 0);
		pipe_node->left = left;
		pipe_node->right = right;
		left = pipe_node;  // Continue building the pipeline
    }

    return left;
}

// t_ASTNode *parse_list(t_Token **token) {
//     t_ASTNode *left = parse_pipeline(token);  // Parse first pipeline
//     if (!left)
//         return NULL;

//     while (*token && (*token)->kind == TK_OPERATOR) {
//         t_NodeType type;
//         if (strcmp((*token)->word, ";") == 0)
//             type = NODE_SEQUENCE;
//         // else if (strcmp((*token)->word, "&&") == 0)
//         //     type = NODE_AND;
//         // else if (strcmp((*token)->word, "||") == 0)
//         //     type = NODE_OR;
//         else
//             break;

//         *token = (*token)->next;  // Consume operator
//         t_ASTNode *right = parse_pipeline(token);  // Parse next command
//         if (!right) {
//             fprintf(stderr, "Syntax error: expected command after operator\n");
//             return left;
//         }

//         // Create a SEQUENCE, AND, or OR node
//         t_ASTNode *seq_node = new_ast_node(type, NULL, NULL, 0);
//         seq_node->left = left;
//         seq_node->right = right;
//         left = seq_node;  // Continue building
//     }

//     return left;
// }

// AST Printer
// Helper function to print indentation
void print_indent(int depth) {
    for (int i = 0; i < depth; i++)
        printf("  ");  // Two spaces per level
}

// void print_node(t_ASTNode *node)
// {
//     switch (node->type)
//     {
//         case NODE_COMMAND:
//             printf("NODE_COMMAND: ");
//             for (int i = 0; node->args && node->args[i]; i++)
//                 printf("%s ", node->args[i]);
//             printf("\n");
//             break;
//         case NODE_PIPE:
//             printf("NODE_PIPE\n");
//             break;
//         case NODE_SEQUENCE:
//             printf("NODE_SEQUENCE\n");
//             break;
//         default:
//             printf("UNKNOWN NODE TYPE\n");
//     }
// }

// Function to print the AST
void print_ast(t_ASTNode *node, int depth) {
    if (!node)
        return;

    print_indent(depth);

    // Print node type
    switch (node->type) {
        case NODE_COMMAND:
            printf("NODE_COMMAND: ");
            for (int i = 0; node->args && node->args[i]; i++)
                printf("%s ", node->args[i]);
            printf("\n");
            break;
        case NODE_PIPE:
            printf("NODE_PIPE\n");
            break;
        case NODE_REDIRECT:
            printf("NODE_REDIRECT (%s) -> %s\n", 
                   node->redirect_type == 1 ? ">" :
                   node->redirect_type == 2 ? ">>" :
                   node->redirect_type == 3 ? "<" : "?", 
                   node->filename);
            break;
        case NODE_SEQUENCE:
            printf("NODE_SEQUENCE\n");
            break;
        default:
            printf("UNKNOWN NODE TYPE\n");
    }

    // Recursively print left and right children
    if (node->left)
        print_ast(node->left, depth + 1);
    if (node->right)
        print_ast(node->right, depth + 1);
}

int main(void)
{
    char *line;
    t_Token *tokens;
    t_ASTNode *ast;

    while (1)
    {
        line = readline("minishell> ");
        if (!line) {  // Handle Ctrl+D (EOF)
            printf("\nexit\n");
            break;
        }
        
        if (*line)  // Add non-empty input to history
            add_history(line);

        // Tokenize the input
        tokens = tokenizer(line);
        if (!tokens) {
            printf("Error: Tokenization failed\n");
            free(line);
            continue;
        }

		// Show tokens
		show_tokens(tokens);
		printf("\n\n\n");

        // Parse tokens into AST
        ast = parse_pipeline(&tokens);
        if (!ast) {
            printf("Error: Parsing failed\n");
            free_tokens(tokens);
            free(line);
            continue;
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
    
    return 0;
}
