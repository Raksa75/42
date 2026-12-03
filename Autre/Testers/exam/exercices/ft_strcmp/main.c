#include <stdio.h>
int	ft_strcmp(char *s1, char *s2);
int	main(int ac, char **av)
{
	char	*s1 = ac > 1 ? av[1] : "";
	char	*s2 = ac > 2 ? av[2] : "";
	printf("ft_strcmp(\"%s\", \"%s\") = %d\n", s1, s2, ft_strcmp(s1, s2));
	return (0);
}
