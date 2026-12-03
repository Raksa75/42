#include <stdio.h>
#include <stdlib.h>
char	**ft_split(char *str);
int	main(int ac, char **av)
{
	char	*s = ac > 1 ? av[1] : "";
	char	**t = ft_split(s);
	int		i = 0;
	printf("ft_split(\"%s\") =", s);
	if (!t)
		return (printf(" NULL\n"), 0);
	while (i < 1000 && t[i])
	{
		printf(" [%s]", t[i]);
		i++;
	}
	printf(" puis NULL (%d mot%s)\n", i, i > 1 ? "s" : "");
	return (0);
}
