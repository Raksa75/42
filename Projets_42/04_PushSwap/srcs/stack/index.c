/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   index.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:22:59 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/14 15:35:48 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//Si la liste est trier 1, sinon 0
int	is_sorted(t_node *a)
{
	t_node	*temp;

	if (!a)
		return (1);
	temp = a;
	while (temp->next != NULL)
	{
		if (temp->value > temp->next->value)
			return (0);
		temp = temp->next;
	}
	return (1);
}

//Asigne l'index a touts les elements de la stack
void	assign_index(t_node *a)
{
	int		count;
	t_node	*cmp;
	t_node	*cur;

	if (!a)
		return ;
	cur = a;
	while (cur != NULL)
	{
		count = 0;
		cmp = a;
		while (cmp != NULL)
		{
			if (cur->value > cmp->value)
				count++;
			cmp = cmp->next;
		}
		cur->index = count;
		cur = cur->next;
	}
}
