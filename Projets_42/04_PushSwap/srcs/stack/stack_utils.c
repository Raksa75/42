/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 13:58:36 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/14 14:17:46 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//Creer un nouveau node et lui donne sa value
t_node	*node_new(int value)
{
	t_node	*new;

	new = malloc(sizeof(t_node));
	if (!new)
		return (NULL);
	new->next = NULL;
	new->index = 0;
	new->value = value;
	return (new);
}

//Rajoute new a la fin de la stack
void	stack_add_back(t_node **top, t_node *new)
{
	t_node	*temp;

	if (!top || !new)
		return ;
	else if (!*top)
		*top = new;
	else
	{
		temp = *top;
		while (temp->next != NULL)
			temp = temp->next;
		temp->next = new;
	}
}

//Free la stack
void	stack_free(t_node **top)
{
	t_node	*actu;
	t_node	*next;

	if (!top || !*top)
		return ;
	actu = *top;
	while (actu->next != NULL)
	{
		next = actu->next;
		free(actu);
		actu = next;
	}
	free(actu);
	*top = NULL;
}
