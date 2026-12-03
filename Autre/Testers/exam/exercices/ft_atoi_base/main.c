#include <stdio.h>
#include <stdlib.h>
int	ft_atoi_base(const char *str, int str_base);
int	main(int ac, char **av)
{
	char	*s = ac > 1 ? av[1] : "";
	int		b = ac > 2 ? atoi(av[2]) : 10;
	printf("ft_atoi_base(\"%s\", %d) = %d\n", s, b, ft_atoi_base(s, b));
	return (0);
}
