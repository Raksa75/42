#include <stdio.h>
#include <stdlib.h>
void	ft_swap(int *a, int *b);
int	main(int ac, char **av)
{
	int	a = ac > 1 ? atoi(av[1]) : 9;
	int	b = ac > 2 ? atoi(av[2]) : 6;
	printf("avant : a = %d, b = %d\n", a, b);
	ft_swap(&a, &b);
	printf("apres : a = %d, b = %d\n", a, b);
	return (0);
}
