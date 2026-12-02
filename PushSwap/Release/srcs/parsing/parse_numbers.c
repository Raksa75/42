/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_numbers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:08:00 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/02 15:27:02 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	check_number(const char *str, int *out)
{
	int	i;
	int	flag;

	i = -1;
	flag = 0;
	while (str[++i] != '\0')
	{
		if ((str[i] > '0' && str[i] < '9') || (str[i] == '-' && flag == 0))
		{//si str ne contient que chiffre ou -
			if (str[i] == '-')
				flag++;
		}
		else
			return (0);//ce nest pas un chiffre ou -, pas valide
	}
	return (1);
}

//renvoie 1 si le nombre est good, 0 si mauvais
int	read_number(const char *str, int *out) //str = string input, out result
{
	int	valid;

	valid = check_number(str, out);
	if (valid == 0)
		return (0);
	else 
		
}
