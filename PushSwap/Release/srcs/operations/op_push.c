/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_push.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:35:30 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/01 13:42:07 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//OPERATION PUSH PA/PB

#include "push_swap.h"

void	st_push(t_node **from, t_node **to)
{
	t_node	*temp;

	if (!from || !(*from))
		return ;
	temp = *from;
	*from = temp->next;
	temp->next = *to;
	*to = temp;
}

void	pa(t_ps *ps)
{
	if (!ps || ps->size_b < 1)
		return ;
	st_push(&ps->b, &ps->a);
	ft_printf("pa\n");
	ps->count[PA]++;
	ps->size_a++;
	ps->size_b--;
}

void	pb(t_ps *ps)
{
	if (!ps || ps->size_a < 1)
		return ;
	st_push(&ps->a, &ps->b);
	ft_printf("pb\n");
	ps->count[PB]++;
	ps->size_b++;
	ps->size_a--;
}
