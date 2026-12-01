/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_swap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:34:09 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/01 13:17:02 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//OPERATION SWAP SA/SB/SS

#include "push_swap.h"

void	st_swap(t_node **top)
{
	t_node	*temp;

	if (!top || !*top || !(*top)->next)
		return ;
	temp = (*top)->next;
	(*top)->next = temp->next;
	temp->next = *top;
	*top = temp;
}

void	sa(t_ps *ps)
{
	if (!ps || ps->size_a < 2)
		return ;
	st_swap(&ps->a);
	ps->count[SA]++;
	ft_printf("sa\n");
}

void	sb(t_ps *ps)
{
	if (!ps || ps->size_b < 2)
		return ;
	st_swap(&ps->b);
	ps->count[SB]++;
	ft_printf("sb\n");
}

void	ss(t_ps *ps)
{
	if (!ps)
		return ;
	st_swap(&ps->a);
	st_swap(&ps->b);
	ps->count[SS]++;
	ft_printf("ss\n");
}
