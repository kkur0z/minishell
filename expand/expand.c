/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 00:46:10 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/08 13:35:10 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "expand.h"

void	append_char(char **s, char c)
{
	size_t	size;
	char	*new;

	size = 2;
	if (*s)
		size += ft_strlen(*s);
	new = malloc(size);
	if (!new)
	{
		ft_putstr_fd("malloc", STDERR_FILENO);
		return ;
	}
	if (*s)
		ft_strlcpy(new, *s, size);
	new[size - 2] = c;
	new[size - 1] = '\0';
	if (*s)
		free(*s);
	*s = new;
}

bool	is_variable(char *s)
{
	return (s[0] == '$' && (ft_isalnum(s[1]) || s[1] == '_'));
}

void	expand_variable_str(char **dst, char **rest, char *p, t_shell_state *shell_state)
{
	char	*name;
	char	*value;

	name = calloc(1, sizeof(char));
	if (!name)
	{
		ft_putstr_fd("calloc", STDERR_FILENO);
		return ;
	}
	p++;
	append_char(&name, *p++);
	while ((ft_isalnum(*p) || *p == '_'))
		append_char(&name, *p++);
	//value = getenv(name);
	value = find_env_var_in_state(shell_state->env, name);
	free(name);
	if (value)
		while (*value)
			append_char(dst, *value++);
	*rest = p;
}

void	append_single_quote(char **dst, char **rest, char *p)
{
	if (*p == SINGLE_QUOTE)
	{
		append_char(dst, *p++);
		while (*p != SINGLE_QUOTE)
		{
			if (*p == '\0')
			{
				ft_putstr_fd("Unclosed single quote", STDERR_FILENO);
				return ;
			}
			append_char(dst, *p++);
		}
		append_char(dst, *p++);
		*rest = p;
	}
	else
		ft_putstr_fd("Expected single quote", STDERR_FILENO);
}

void	append_double_quote(char **dst, char **rest, char *p, t_shell_state *shell_state)
{
	if (*p == DOUBLE_QUOTE)
	{
		append_char(dst, *p++);
		while (*p != DOUBLE_QUOTE)
		{
			if (*p == '\0')
			{
				ft_putstr_fd("Unclosed double quote", STDERR_FILENO);
				return ;
			}
			else if (is_variable(p))
				expand_variable_str(dst, &p, p, shell_state);
			else
				append_char(dst, *p++);
		}
		append_char(dst, *p++);
		*rest = p;
	}
	else
		ft_putstr_fd("Expected double quote", STDERR_FILENO);
}

char	*expand_arg(char *arg, t_shell_state *shell_state)
{
	char	*new_word;
	char	*p;

	if (!arg)
		return (NULL);
	p = arg;
	new_word = calloc(1, sizeof(char));
	if (!new_word)
	{
		printf("malloc error\n");
		return (NULL);
	}
	while (*p && !is_metacharacter(*p))
	{
		if (*p == SINGLE_QUOTE)
		{
			// printf("SINGLE_QUOTE caught\n");
			append_single_quote(&new_word, &p, p);
		}
		else if (*p == DOUBLE_QUOTE)
		{
			// printf("DOUBLE_QUOTE caught\n");
			append_double_quote(&new_word, &p, p, shell_state);
		}
		else if (is_variable(p))
		{
			// printf("is_variable caught\n");
			expand_variable_str(&new_word, &p, p, shell_state);
		}
		else
			append_char(&new_word, *p++);
	}
	free(arg);
	return (new_word);
}

void	expand_args(t_ASTNode *node, t_shell_state *shell_state)
{
	int		i;
	char	*new_arg;
	
	i = 0;
	if (node->args == NULL)
		return ;
	while (node->args[i] != NULL)
	{
		// printf("node->args[%d]: [%s]\n", i, node->args[i]);
		// printf("%s", node->args[i]);
		new_arg = expand_arg(node->args[i], shell_state);
   		// printf("-> %s\n", new_arg);
		// free(node->args[i]);
		node->args[i++] = new_arg;
	}
}

void	expand_redir_path(t_ASTNode *node, t_shell_state *shell_state)
{
	t_redir_node *curr;
	
	if (!node || !node->redirects || !node->redirects->head)
		return ;
	curr = node->redirects->head;
	while (curr)
	{
		if (curr->filename)
			curr->filename = expand_arg(curr->filename, shell_state);
        curr = curr->next;
    }
}

void	expand_var(t_ASTNode *node, t_shell_state *shell_state)
{
	if (node)
	{
		expand_args(node, shell_state);
		expand_redir_path(node, shell_state);
	}
	if (node->left)
		expand_var(node->left, shell_state);
	if (node->right)
		expand_var(node->right, shell_state);
}

void	expand_quote_removal(t_ASTNode *node)
{
	if (!node)
		return ;
	quote_removal(node);
	if (node->left)
		expand_quote_removal(node->left);
	if (node->right)
		expand_quote_removal(node->right);
}

void	expand(t_ASTNode *node, t_shell_state *shell_state)
{
	if (!node)
		return ;
	expand_var(node, shell_state);
	expand_quote_removal(node);
}
