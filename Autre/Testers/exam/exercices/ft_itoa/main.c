#include <stdio.h>
#include <stdlib.h>
char	*ft_itoa(int nbr);
int	main(int ac, char **av)
{
	int		n = ac > 1 ? (int)atol(av[1]) : 0;
	char	*s = ft_itoa(n);
	printf("ft_itoa(%d) = \"%s\"\n", n, s ? s : "(NULL)");
	free(s);
	return (0);
}
