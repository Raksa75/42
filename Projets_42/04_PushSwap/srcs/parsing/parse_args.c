/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:38:39 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/14 16:55:28 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//Pour la norme et le nb de ligne, free A et return 0
static int	fail(t_ps *ps)
{
	stack_free(&ps->a);
	return (0);
}

//Remplis la stack A tant que argc n'est pas finis
int	fill_stack(t_ps *ps, int argc, char **argv, int start)
{
	int		i;
	int		nb;
	t_node	*new;

	i = start;
	while (i < argc)
	{
		if (read_number(argv[i], &nb) == 0)
			return (fail(ps));
		new = node_new(nb);
		if (!new)
			return (fail(ps));
		stack_add_back(&ps->a, new);
		ps->size_a++;
		i++;
	}
	if (has_duplicates(ps->a) == 1)
		return (fail(ps));
	return (1);
}

//Regarde si au debut des arguments un flag est present
int	parse_options(t_ps *ps, int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc && argv[i][0] == '-' && argv[i][1] == '-')
	{
		if (ft_strncmp(argv[i], "--simple", 9) == 0)
			ps->strategy = SIMPLE;
		else if (ft_strncmp(argv[i], "--medium", 9) == 0)
			ps->strategy = MEDIUM;
		else if (ft_strncmp(argv[i], "--complex", 10) == 0)
			ps->strategy = COMPLEX;
		else if (ft_strncmp(argv[i], "--adaptive", 11) == 0)
			ps->strategy = ADAPTIVE;
		else if (ft_strncmp(argv[i], "--bench", 8) == 0)
			ps->bench = 1;
		else
			return (-1);
		i++;
	}
	return (i);
}
