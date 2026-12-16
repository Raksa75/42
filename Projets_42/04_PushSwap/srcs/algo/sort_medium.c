/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 13:55:41 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/16 15:50:46 by luhartma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	int_sqrt(int n)
{
	int	root;

	root = 0;
	while ((root + 1) * (root + 1) <= n)
		root++;
	return (root);
}

static void	push_chunks(t_ps *ps, int chunk)
{
	int	i;

	i = 0;
	while (ps->size_a > 0)
	{
		if (ps->a->index <= i)
		{
			pb(ps);
			rb(ps);
			i++;
		}
		else if (ps->a->index <= i + chunk)
		{
			pb(ps);
			i++;
		}
		else
			ra(ps);
	}
}

static int	find_max_pos(t_node *b)
{
	int	max;
	int	max_pos;
	int	pos;

	max = -1;
	max_pos = 0;
	pos = 0;
	while (b != NULL)
	{
		if (b->index > max)
		{
			max = b->index;
			max_pos = pos;
		}
		pos++;
		b = b->next;
	}
	return (max_pos);
}

static void	max_to_top(t_ps *ps)
{
	int	pos;

	pos = find_max_pos(ps->b);
	if (pos <= ps->size_b / 2)
	{
		while (pos > 0)
		{
			rb(ps);
			pos--;
		}
	}
	else
	{
		pos = ps->size_b - pos;
		while (pos > 0)
		{
			rrb(ps);
			pos--;
		}
	}
}

void	sort_medium(t_ps *ps)
{
	int	root;

	if (!ps)
		return ;
	root = int_sqrt(ps->size_a);
	push_chunks(ps, root + root / 2);
	while (ps->size_b > 0)
	{
		max_to_top(ps);
		pa(ps);
	}
}
