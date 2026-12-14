/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:55:39 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/14 17:07:55 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_ps	ps;
	int		start;

	if (argc < 2)
		return (0);
	ft_bzero(&ps, sizeof(t_ps));
	start = parse_options(&ps, argc, argv);
	if (start == -1 || fill_stack(&ps, argc, argv, start) == 0)
	{
		write(2, "Error\n", 6);
		return (1);
	}
	assign_index(ps.a);
	ft_printf("disorder : %d%%\n", (int)(compute_disorder(ps.a) * 100));
	if (!is_sorted(ps.a))
	{
		if (ps.size_a == 2)
			sort_two(&ps);
		else if (ps.size_a == 3)
			sort_three(&ps);
	}
	if (ps.bench)
		print_bench(&ps);
	stack_free(&ps.a);
	return (0);
}
