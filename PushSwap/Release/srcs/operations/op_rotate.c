/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_rotate.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:35:57 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/02 14:41:40 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//OPERATION ROTATE RA/RB/RR

#include "push_swap.h"

void	st_rotate(t_node **top)
{
	t_node	*temp;
	t_node	*first;

	if (!top || !*top || !(*top)->next)
		return ;
	temp = (*top)->next;
	first = *top;
	while (temp->next != NULL)
		temp = temp->next;
	*top = first->next;
	temp->next = first;
	first->next = NULL;
}

void	ra(t_ps *ps)
{
	if (!ps || ps->size_a < 2)
		return ;
	st_rotate(&ps->a);
	ps->count[RA]++;
	ft_printf("ra\n");
}

void	rb(t_ps *ps)
{
	if (!ps || ps->size_b < 2)
		return ;
	st_rotate(&ps->b);
	ps->count[RB]++;
	ft_printf("rb\n");
}

void	rr(t_ps *ps)
{
	if (!ps)
		return ;
	st_rotate(&ps->a);
	st_rotate(&ps->b);
	ft_printf("rr\n");
	ps->count[RR]++;
}
