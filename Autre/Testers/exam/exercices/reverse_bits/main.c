#include <stdio.h>
#include <stdlib.h>
unsigned char	reverse_bits(unsigned char octet);
int	main(int ac, char **av)
{
	unsigned char	c = ac > 1 ? (unsigned char)atoi(av[1]) : 0;
	printf("reverse_bits(%d) = %d\n", c, reverse_bits(c));
	return (0);
}
