/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:04:52 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/14 17:15:13 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//Affiche nom/nb associe
static void	put_op(char *name, long nb)
{
	ft_putstr_fd(name, 2);
	ft_putnbr_fd(nb, 2);
}

//Affiche chaque operation par put_op
static void	put_counts(t_ps *ps)
{
	ft_putstr_fd("[bench]", 2);
	put_op(" sa: ", ps->count[SA]);
	put_op(" sb: ", ps->count[SB]);
	put_op(" ss: ", ps->count[SS]);
	put_op(" pa: ", ps->count[PA]);
	put_op(" pb: ", ps->count[PB]);
	ft_putstr_fd("\n", 2);
	ft_putstr_fd("[bench]", 2);
	put_op(" ra: ", ps->count[RA]);
	put_op(" rb: ", ps->count[RB]);
	put_op(" rr: ", ps->count[RR]);
	put_op(" rra: ", ps->count[RRA]);
	put_op(" rrb: ", ps->count[RRB]);
	put_op(" rrr: ", ps->count[RRR]);
	ft_putstr_fd("\n", 2);
}

//Additionne total, affiche total et affiche appelle put_counts
void	print_bench(t_ps *ps)
{
	long	total;
	int		i;

	total = 0;
	i = 0;
	while (i < 11)
	{
		total = total + ps->count[i];
		i++;
	}
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(total, 2);
	ft_putstr_fd("\n", 2);
	put_counts(ps);
}
