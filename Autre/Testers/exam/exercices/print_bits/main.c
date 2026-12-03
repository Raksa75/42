#include <stdio.h>
#include <stdlib.h>
void	print_bits(unsigned char octet);
int	main(int ac, char **av)
{
	unsigned char	c = ac > 1 ? (unsigned char)atoi(av[1]) : 0;
	printf("print_bits(%d) affiche : [", c);
	fflush(stdout);
	print_bits(c);
	fflush(stdout);
	printf("]\n");
	return (0);
}
