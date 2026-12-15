/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 13:55:34 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/15 14:48:43 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//On cherche le min de la liste
static int	find_min_pos(t_node *a)
{
	t_node	*temp;
	int		min;
	int		min_pos;
	int		pos;

	if (!a)
		return (0);
	temp = a;
	min_pos = 0;
	min = a->value;
	pos = 0;
	while (temp != NULL)
	{
		if (temp->value < min)
		{
			min_pos = pos;
			min = temp->value;
		}
		pos++;
		temp = temp->next;
	}
	return (min_pos);
}

//Division de la fonction sort_simple qui etait trop longue
static void	min_to_top(t_ps *ps)
{
	int	pos;

	pos = find_min_pos(ps->a);
	if (pos <= ps->size_a / 2)
	{
		while (pos > 0)
		{
			ra(ps);
			pos--;
		}
	}
	else
	{
		pos = ps->size_a - pos;
		while (pos > 0)
		{
			rra(ps);
			pos--;
		}
	}
}

//On mets le min dans b, jusqu'q ce que a soit vide, puis on rabat tout dans a
void	sort_simple(t_ps *ps)
{
	if (!ps)
		return ;
	while (ps->size_a > 0)
	{
		min_to_top(ps);
		pb(ps);
	}
	while (ps->size_b > 0)
		pa(ps);
}
