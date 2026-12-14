/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:32:36 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/14 16:41:56 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	compute_disorder(t_node *a)
{
	long	total;
	long	mistakes;
	t_node	*cur;
	t_node	*cmp;

	total = 0;
	mistakes = 0;
	cur = a;
	while (cur != NULL)
	{
		cmp = cur->next;
		while (cmp != NULL)
		{
			if (cur->value > cmp->value)
				mistakes++;
			total++;
			cmp = cmp->next;
		}
		cur = cur->next;
	}
	if (total == 0)
		return (0.0);
	return ((double)mistakes / total);
}
