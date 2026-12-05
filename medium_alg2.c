/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_alg2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ojamleh <ojamleh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:31:39 by oaljausi          #+#    #+#             */
/*   Updated: 2026/12/05 13:42:29 by ojamleh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stacks.h"

void	push_one_chunk(t_stack **a, t_stack **b, t_chunk chunk,
		t_bench *bench)
{
	int	j;

	j = stack_size(*a);
	while (j > 0 && *a)
	{
		if ((*a)->rank >= chunk.start && (*a)->rank <= chunk.end)
			pb(a, b, bench, 1);
		else
			ra(a, bench, 1);
		j--;
	}
}

void	set_chunk(t_chunk *chunk, int size, int chunk_size, int i)
{
	chunk->start = i * chunk_size;
	if (i == get_chunk_count(size) - 1)
		chunk->end = size - 1;
	else
		chunk->end = chunk->start + chunk_size - 1;
}

void	push_chunks(t_stack **a, t_stack **b, t_bench *bench)
{
	int		size;
	int		count;
	int		chunk_size;
	int		i;
	t_chunk	chunk;

	if (!*a)
		return ;
	size = stack_size(*a);
	assign_ranks(*a);
	count = get_chunk_count(size);
	chunk_size = get_chunk_size(size);
	i = 0;
	while (i < count)
	{
		set_chunk(&chunk, size, chunk_size, i);
		push_one_chunk(a, b, chunk, bench);
		i++;
	}
}

void	move_max_to_top(t_stack **b, int position, int size, t_bench *bench)
{
	int	i;

	if (position <= size / 2)
	{
		while (position)
		{
			rb(b, bench, 1);
			position--;
		}
	}
	else
	{
		i = size - position;
		while (i)
		{
			rrb(b, bench, 1);
			i--;
		}
	}
}

int	get_max_position(t_stack *b, int max)
{
	int	position;
	int	i;

	position = 0;
	i = 0;
	while (b)
	{
		if (b->value == max)
			position = i;
		b = b->next;
		i++;
	}
	return (position);
}
