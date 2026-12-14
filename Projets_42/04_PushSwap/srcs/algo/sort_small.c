/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:23:02 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/14 16:29:01 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//Trie special si la liste a 2 elements
void	sort_two(t_ps *ps)
{
	if (!ps)
		return ;
	if (ps->a->value > ps->a->next->value)
		sa(ps);
}

//Trie special si la liste a 3 elements
void	sort_three(t_ps *ps)
{
	int	first;
	int	second;
	int	third;

	if (!ps)
		return ;
	first = ps->a->value;
	second = ps->a->next->value;
	third = ps->a->next->next->value;
	if (first > second && first > third)
		ra(ps);
	else if (second > first && second > third)
		rra(ps);
	if (ps->a->value > ps->a->next->value)
		sa(ps);
}
