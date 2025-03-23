/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirects.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 11:38:10 by kkurose           #+#    #+#             */
/*   Updated: 2025/03/21 15:22:31 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef REDIRECTS_H
# define REDIRECTS_H

#include "../parse/parser.h"
#include "fcntl.h"

void	redirects(t_ASTNode *cmd);
void	reset_redirects(t_ASTNode *cmd);

#endif