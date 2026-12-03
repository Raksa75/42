#include <stdio.h>
#include <stdlib.h>
int	is_power_of_2(unsigned int n);
int	main(int ac, char **av)
{
	unsigned int	n = ac > 1 ? (unsigned int)strtoul(av[1], NULL, 10) : 0;
	printf("is_power_of_2(%u) = %d\n", n, is_power_of_2(n));
	return (0);
}
