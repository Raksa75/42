#include <stdio.h>
void	ft_putstr(char *str);
int	main(int ac, char **av)
{
	char	*s = ac > 1 ? av[1] : "";
	printf("ft_putstr(\"%s\") affiche : [", s);
	fflush(stdout);
	ft_putstr(s);
	fflush(stdout);
	printf("]\n");
	return (0);
}
