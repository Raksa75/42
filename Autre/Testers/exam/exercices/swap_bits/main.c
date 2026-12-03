#include <stdio.h>
#include <stdlib.h>
unsigned char	swap_bits(unsigned char octet);
int	main(int ac, char **av)
{
	unsigned char	c = ac > 1 ? (unsigned char)atoi(av[1]) : 0;
	printf("swap_bits(%d) = %d\n", c, swap_bits(c));
	return (0);
}
