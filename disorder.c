/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oaljausi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:57:04 by oaljausi          #+#    #+#             */
/*   Updated: 2026/12/05 13:57:06 by oaljausi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stacks.h"

double	compute_disorder(t_stack *stack_a)
{
	t_stack	*i;
	t_stack	*j;
	int		inversions;
	int		total_pairs;
	int		n;

	n = stack_size(stack_a);
	if (n < 2)
		return (0.0);
	inversions = 0;
	i = stack_a;
	while (i)
	{
		j = i->next;
		while (j)
		{
			if (i->value > j->value)
				inversions++;
			j = j->next;
		}
		i = i->next;
	}
	total_pairs = (n * (n - 1)) / 2;
	return ((double)inversions / total_pairs);
}

void	when_3elems(t_stack **a, t_stack **b, t_bench *bench)
{
	int	min;

	min = get_min_position(*a);
	if (min == 0)
	{
		pb(a, b, bench, 1);
		sa(a, bench, 1);
		pa(a, b, bench, 1);
	}
	else if (min == 1 && ft_lstlast(*a)->value > (*a)->value)
		sa(a, bench, 1);
	else if (min == 1)
		ra(a, bench, 1);
	else if (min == 2 && (*a)->value < (*a)->next->value)
		rra(a, bench, 1);
	else
	{
		sa(a, bench, 1);
		rra(a, bench, 1);
	}
}

void	when_5elems(t_stack **a, t_stack **b, t_bench *bench)
{
	int	pos;
	int	i;

	pos = get_min_position(*a);
	i = 0;
	while (i < pos)
	{
		ra(a, bench, 1);
		i++;
	}
	pb(a, b, bench, 1);
	pos = get_min_position(*a);
	i = 0;
	while (i < pos)
	{
		ra(a, bench, 1);
		i++;
	}
	pb(a, b, bench, 1);
	when_3elems(a, b, bench);
	pa(a, b, bench, 1);
	pa(a, b, bench, 1);
}

int	stack_size(t_stack *stack)
{
	int	count;

	count = 0;
	while (stack)
	{
		count++;
		stack = stack->next;
	}
	return (count);
}
