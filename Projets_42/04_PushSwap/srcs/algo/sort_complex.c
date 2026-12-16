/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 13:55:55 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/16 15:49:47 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//combien de passe a faire pour savoir combien de bits = index max
static int	get_max_bits(int size)
{
	int	max;
	int	bits;

	max = size - 1;
	bits = 0;
	while (max > 0)
	{
		max = max / 2;
		bits++;
	}
	return (bits);
}

//On cherche le bit demander de l'index demander, si cest 0 on push, 
//sinon rotate. Une fois A vide, on push A
static void	radix_pass(t_ps *ps, int div)
{
	int	count;

	count = ps->size_a;
	while (count > 0)
	{
		if ((ps->a->index / div) % 2 == 0)
			pb(ps);
		else
			ra(ps);
		count--;
	}
	while (ps->size_b > 0)
		pa(ps);
}

//Passage de bit par bit pour trier la liste
void	sort_complex(t_ps *ps)
{
	int	max_bits;
	int	bit;
	int	div;

	max_bits = get_max_bits(ps->size_a);
	bit = 0;
	div = 1;
	while (bit < max_bits)
	{
		radix_pass(ps, div);
		div = div * 2;
		bit++;
	}
}
