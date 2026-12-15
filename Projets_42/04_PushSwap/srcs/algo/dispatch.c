/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatch.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 13:37:53 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/15 13:53:55 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_stack(t_ps *ps)
{
	if (!ps || is_sorted(ps->a) == 1)
		return ;
	if (ps->strategy == ADAPTIVE)
	{
		if (ps->size_a == 2)
		{
			sort_two(ps);
			return ;
		}
		else if (ps->size_a == 3)
		{
			sort_three(ps);
			return ;
		}
	}
	if ((ps->strategy == SIMPLE)
		|| (ps->strategy == ADAPTIVE && ps->disorder < 0.2))
		sort_simple(ps);
	else if ((ps->strategy == MEDIUM)
		|| (ps->strategy == ADAPTIVE && ps->disorder < 0.5))
		sort_medium(ps);
	else
		sort_complex(ps);
}
