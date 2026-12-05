/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_alg.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ojamleh <ojamleh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 18:14:33 by oaljausi          #+#    #+#             */
/*   Updated: 2026/12/05 13:41:20 by ojamleh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stacks.h"

int	get_max(t_stack *stack)
{
	t_stack	*max;

	if (!stack)
		return (0);
	max = stack;
	while (stack->next)
	{
		stack = stack->next;
		if (max->value < stack->value)
			max = stack;
	}
	return (max->value);
}

void	assign_ranks(t_stack *stack)
{
	t_stack	*current;

	current = stack;
	while (current)
	{
		current->rank = get_rank(stack, current->value);
		current = current->next;
	}
}
