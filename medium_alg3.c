/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   meduim_alg3.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ojamleh <ojamleh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:33:20 by oaljausi          #+#    #+#             */
/*   Updated: 2026/12/05 13:48:42 by ojamleh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stacks.h"

int	get_rank(t_stack *stack, int value)
{
	int		rank;
	t_stack	*current;

	current = stack;
	rank = 0;
	while (current)
	{
		if (current->value < value)
			rank++;
		current = current->next;
	}
	return (rank);
}

int	get_chunk_count(int size)
{
	int	chunks;
	int	i;

	i = 0;
	while (i * i < size)
		i++;
	chunks = i;
	return (chunks);
}

int	get_chunk_size(int size)
{
	int	chunk;

	chunk = size / get_chunk_count(size);
	return (chunk);
}

void	push_back(t_stack **a, t_stack **b, t_bench *bench)
{
	int	max;
	int	position;
	int	size;

	while (*b)
	{
		size = stack_size(*b);
		max = get_max(*b);
		position = get_max_position(*b, max);
		move_max_to_top(b, position, size, bench);
		pa(a, b, bench, 1);
	}
}

void	medium_alg(t_stack **a, t_stack **b, t_bench *bench)
{
	push_chunks(a, b, bench);
	push_back(a, b, bench);
}
