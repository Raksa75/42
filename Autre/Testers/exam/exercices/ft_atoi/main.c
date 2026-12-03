#include <stdio.h>
int	ft_atoi(const char *str);
int	main(int ac, char **av)
{
	char	*s = ac > 1 ? av[1] : "";
	printf("ft_atoi(\"%s\") = %d\n", s, ft_atoi(s));
	return (0);
}
