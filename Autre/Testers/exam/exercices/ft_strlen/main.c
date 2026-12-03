#include <stdio.h>
int	ft_strlen(char *str);
int	main(int ac, char **av)
{
	char	*s = ac > 1 ? av[1] : "";
	printf("ft_strlen(\"%s\") = %d\n", s, ft_strlen(s));
	return (0);
}
