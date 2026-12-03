#include <stdio.h>
#include <stdlib.h>
void	sort_int_tab(int *tab, unsigned int size);
int	main(int ac, char **av)
{
	int	*tab = malloc(sizeof(int) * (ac > 1 ? ac - 1 : 1));
	int	i;
	for (i = 1; i < ac; i++)
		tab[i - 1] = atoi(av[i]);
	sort_int_tab(tab, ac - 1);
	printf("trie :");
	for (i = 0; i < ac - 1; i++)
		printf(" %d", tab[i]);
	printf("\n");
	free(tab);
	return (0);
}
