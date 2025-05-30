/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   defined.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 14:55:01 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:29:56 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DEFINED_H
# define DEFINED_H

typedef struct s_env_var
{
	char				*key;
	char				*value;
	bool				exported;
	struct s_env_var	*next;
}						t_env_var;

# define MAX_FD_TRACKED 10

typedef enum e_env_set_mode
{
	ENV_MODE_SET_ONLY,
	ENV_MODE_EXPORT,
	ENV_MODE_APPEND,
	ENV_MODE_APPEND_EXPORT
}						t_env_set_mode;

typedef enum e_NodeType
{
	NODE_COMMAND,
	NODE_PIPE,
	NODE_REDIRECT,
	NODE_SEQUENCE
}						t_NodeType;

typedef enum e_RedirType
{
	REDIR_IN,
	REDIR_HEREDOC,
	REDIR_OUT,
	REDIR_APP,
	REDIR_ERR,
	REDIR_NULL
}						t_RedirType;

typedef struct s_redir_node
{
	t_RedirType			type;
	char				*filename;
	int					file_fd;
	int					target_fd;
	int					stashed_fd;
	char				*delimiter;
	bool				quoted_delimiter;
	struct s_redir_node	*next;
}						t_redir_node;

typedef struct s_redirects
{
	t_redir_node		*head;
	size_t				count;
	bool				fd_stash_status[MAX_FD_TRACKED];
}						t_redirects;

typedef struct s_shell_state
{
	t_env_var			*env_list;
	int					last_exit_status;
	int					original_stdin;
	int					original_stdout;
	t_redirects			*redirects;
}						t_shell_state;

typedef struct s_ASTNode
{
	t_NodeType			type;
	char				**args;
	t_redirects			*redirects;
	struct s_ASTNode	*left;
	struct s_ASTNode	*right;
}						t_ASTNode;

typedef enum e_TokenKind
{
	TK_WORD,
	TK_OPERATOR,
	TK_REDIRECTION,
	TK_RESERVED,
	TK_EOF
}						t_TokenKind;

typedef struct s_Token
{
	char				*word;
	t_TokenKind			kind;
	char				quote_type;
	struct s_Token		*next;
}						t_Token;

#endif