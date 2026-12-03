/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:40:49 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/02 16:17:19 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include "libft.h"
# include "ft_printf.h"

# define SA 0
# define SB 1
# define SS 2
# define PA 3
# define PB 4
# define RA 5
# define RB 6
# define RR 7
# define RRA 8
# define RRB 9
# define RRR 10

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
}	t_node;

typedef struct s_ps
{
	t_node	*a;
	t_node	*b;
	int		size_a;
	int		size_b;
	long	count[11];
}	t_ps;

void	st_swap(t_node **top);
void	sa(t_ps *ps);
void	sb(t_ps *ps);
void	ss(t_ps *ps);

void	st_push(t_node **from, t_node **to);
void	pa(t_ps *ps);
void	pb(t_ps *ps);

void	st_rotate(t_node **top);
void	ra(t_ps *ps);
void	rb(t_ps *ps);
void	rr(t_ps *ps);

void	st_rrotate(t_node **top);
void	rra(t_ps *ps);
void	rrb(t_ps *ps);
void	rrr(t_ps *ps);

int		read_number(const char *str, int *out);

t_node	*node_new(int value);
void	stack_add_back(t_node **top, t_node *new);
void	stack_free(t_node **top);

#endif
