/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_node_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  parser_node_bonus.c — t_node TREE LIFECYCLE
** ============================================================================
**
**  Three functions:
**     node_new_pipeline   Allocate a leaf wrapping a t_cmd list.
**     node_new_binop      Allocate an inner node (NODE_AND / NODE_OR).
**     node_free           Recursively free a tree.
**
**  THE TREE
**     NODE_PIPELINE → leaf, holds `pipeline` (t_cmd *), left/right unused.
**     NODE_AND/OR   → inner, left and right child pointers, pipeline unused.
**
**  ALLOCATION OWNERSHIP (important to follow carefully)
**
**     node_new_pipeline(pl) — takes ownership of `pl` ON SUCCESS. On
**     alloc failure it does NOT free pl; the caller (parse_pipeline_leaf)
**     handles that cleanup since the caller owns pl at the point of call.
**
**     node_new_binop(t, l, r) — takes ownership of `l` and `r` ON SUCCESS.
**     On alloc failure it does NOT free them either; same reason — the
**     caller (parse_expression's fold loop) handles cleanup, because the
**     ownership of l and r is symmetric and visible at the call site.
**
**     node_free — post-order traversal: frees a leaf's pipeline via
**     cmd_free_list, an inner node's children first, then the node
**     struct itself. NULL-safe at every level.
**
**  WHY ft_calloc EVERYWHERE
**  Zero-initialised structs guarantee unused fields (e.g. left/right on
**  a pipeline node) are NULL, so node_free's recursive descent is safe
**  without explicit field-zeroing in the constructors.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  node_new_pipeline — wrap a t_cmd list as a LEAF in the tree.
**
**    pl  The pipeline. Takes ownership on success; the caller handles
**        cleanup on failure (we don't pre-emptively free).
**
**  Returns the new node, or NULL on alloc fail.
**
**  ft_calloc zero-fills, so left/right start as NULL. The executor
**  will inspect type == NODE_PIPELINE and read `pipeline`; it will
**  never look at left/right for a leaf.
** ----------------------------------------------------------------------------
*/
t_node	*node_new_pipeline(t_cmd *pl)
{
	t_node	*n;

	n = ft_calloc(1, sizeof(t_node));
	if (!n)
		return (NULL);
	n->type = NODE_PIPELINE;
	n->pipeline = pl;
	return (n);
}

/*
** ----------------------------------------------------------------------------
**  node_new_binop — create an inner node (NODE_AND or NODE_OR).
**
**    type   Either NODE_AND or NODE_OR.
**    left   Left subtree (any node type). Takes ownership on success.
**    right  Right subtree (any node type). Takes ownership on success.
**
**  Returns the new node, or NULL on alloc fail.
**
**  The `pipeline` field is left NULL by ft_calloc — only NODE_PIPELINE
**  leaves use it. The executor's switch on `type` ensures we never
**  access the wrong field.
** ----------------------------------------------------------------------------
*/
t_node	*node_new_binop(t_node_type type, t_node *left, t_node *right)
{
	t_node	*n;

	n = ft_calloc(1, sizeof(t_node));
	if (!n)
		return (NULL);
	n->type = type;
	n->left = left;
	n->right = right;
	return (n);
}

/*
** ----------------------------------------------------------------------------
**  node_free — recursively destroy a tree.
**
**    node  Root of the (sub)tree to free. NULL is OK (no-op).
**
**  Post-order:
**     leaf:  cmd_free_list on the pipeline (frees argv, redirs, heredoc
**            fds, cmd structs), then free the node itself.
**     inner: recurse into left, then right, then free the node.
**
**  cmd_free_list handles every part of the pipeline cleanup including
**  closing any open heredoc fds, so we don't need separate logic here.
** ----------------------------------------------------------------------------
*/
void	node_free(t_node *node)
{
	if (!node)
		return ;
	if (node->type == NODE_PIPELINE)
		cmd_free_list(node->pipeline);
	else
	{
		node_free(node->left);
		node_free(node->right);
	}
	free(node);
}
