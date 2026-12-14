/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_errors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:24:43 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/14 14:32:42 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//check si des doublons sont dans le liste. Return 1 oui, 0 non
int	has_duplicates(t_node *a)
{
	t_node	*temp;
	t_node	*temp2;

	if (!a)
		return (0);
	temp = a;
	temp2 = temp->next;
	while (temp->next != NULL)
	{
		while (temp2 != NULL)
		{
			if (temp2->value == temp->value)
				return (1);
			temp2 = temp2->next;
		}
		temp = temp->next;
		temp2 = temp->next;
	}
	return (0);
}
