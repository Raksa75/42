#include <stdio.h>
#include <stdlib.h>
unsigned int	lcm(unsigned int a, unsigned int b);
int	main(int ac, char **av)
{
	unsigned int	a = ac > 1 ? (unsigned int)strtoul(av[1], NULL, 10) : 0;
	unsigned int	b = ac > 2 ? (unsigned int)strtoul(av[2], NULL, 10) : 0;
	printf("lcm(%u, %u) = %u\n", a, b, lcm(a, b));
	return (0);
}
