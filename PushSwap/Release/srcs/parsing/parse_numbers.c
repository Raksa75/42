/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_numbers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nzimmerm <nzimmerm@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:08:00 by nzimmerm          #+#    #+#             */
/*   Updated: 2026/12/02 16:13:28 by nzimmerm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*Check si la string donner est aux normes : chiffres avec seul permis
1er character '-' ou '+'. SI la string est bonne renvoie 1, sinon 0*/
static int	check_number(const char *str)
{
	int	i;
	int	flag;

	flag = 0;
	i = 0;
	if (ft_strlen(str) == 0)
		return (0);
	if (str[i] == '-' || str[i] == '+')
		i++;
	while (str[i] != '\0')
	{
		if ((str[i] >= '0' && str[i] <= '9'))
			flag++;
		else
			return (0);
		i++;
	}
	if (flag != 0)
		return (1);
	return (0);
}

/*Transforme notre string en out entier, tout en checkant le possible overflow*/
static int	str_to_int(const char *str, int *out)
{
	int		i;
	int		signe;
	long	result;

	i = 0;
	result = 0;
	signe = 1;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			signe = -1;
		i++;
	}
	while (str[i] != '\0')
	{
		result = result * 10 + (str[i] - '0');
		if (signe == 1 && result > INT_MAX)
			return (0);
		if (signe == -1 && result > ((long)INT_MAX + 1))
			return (0);
		i++;
	}
	*out = (int)(result * signe);
	return (1);
}

/*Read number regarde la str, mets le chiffre de str dans un int out type
ft_atoi si la chaine est bonne. Renvoie 1 si str est bonne, 0 si mauvaise */
int	read_number(const char *str, int *out)
{
	if (check_number(str) == 0)
		return (0);
	return (str_to_int(str, out));
}
