#include <stdio.h>
char	*ft_strdup(char *src);
int	main(int ac, char **av)
{
	char	*s = ac > 1 ? av[1] : "";
	char	*d = ft_strdup(s);
	if (!d)
		return (printf("ft_strdup(\"%s\") = NULL\n", s), 0);
	printf("ft_strdup(\"%s\") = \"%s\"\n", s, d);
	printf("nouvelle chaine : %s\n", d != s ? "oui" : "non (il faut allouer une copie)");
	return (0);
}
