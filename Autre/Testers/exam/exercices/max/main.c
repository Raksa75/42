#include <stdio.h>
#include <stdlib.h>
int	max(int *tab, unsigned int len);
int	main(int ac, char **av)
{
	int	*tab = malloc(sizeof(int) * (ac > 1 ? ac - 1 : 1));
	int	i;
	printf("max({");
	for (i = 1; i < ac; i++)
	{
		tab[i - 1] = atoi(av[i]);
		printf("%s%d", i > 1 ? ", " : "", tab[i - 1]);
	}
	printf("}, %d) = %d\n", ac - 1, max(tab, ac - 1));
	free(tab);
	return (0);
}
