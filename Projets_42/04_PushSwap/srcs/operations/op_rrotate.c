/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_rrotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:36:29 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/02 15:00:34 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//OPERATION RROTATE RRA/RRB/RRR

#include "push_swap.h"

void	st_rrotate(t_node **top)
{
	t_node	*temp;
	t_node	*last;

	if (!top || !*top || !(*top)->next)
		return ;
	temp = *top;
	while (temp->next->next != NULL)
		temp = temp->next;
	last = temp->next;
	temp->next = NULL;
	last->next = *top;
	*top = last;
}

void	rra(t_ps *ps)
{
	if (!ps || ps->size_a < 2)
		return ;
	st_rrotate(&ps->a);
	ps->count[RRA]++;
	ft_printf("rra\n");
}

void	rrb(t_ps *ps)
{
	if (!ps || ps->size_b < 2)
		return ;
	st_rrotate(&ps->b);
	ps->count[RRB]++;
	ft_printf("rrb\n");
}

void	rrr(t_ps *ps)
{
	if (!ps)
		return ;
	st_rrotate(&ps->a);
	st_rrotate(&ps->b);
	ps->count[RRR]++;
	ft_printf("rrr\n");
}
