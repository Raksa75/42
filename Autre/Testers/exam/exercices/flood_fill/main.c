#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct s_point
{
	int	x;
	int	y;
}	t_point;
void	flood_fill(char **tab, t_point size, t_point begin);
/* arguments : x y ligne1 ligne2 ... (toutes les lignes ont la meme longueur) */
int	main(int ac, char **av)
{
	t_point	size;
	t_point	begin;
	char	**tab;
	if (ac < 4)
		return (0);
	begin.x = atoi(av[1]);
	begin.y = atoi(av[2]);
	size.y = ac - 3;
	size.x = strlen(av[3]);
	tab = malloc(sizeof(char *) * size.y);
	for (int i = 0; i < size.y; i++)
		tab[i] = strdup(av[i + 3]);
	printf("depart (%d, %d), taille %d x %d :\n", begin.x, begin.y, size.x, size.y);
	for (int i = 0; i < size.y; i++)
		printf("  %s\n", tab[i]);
	flood_fill(tab, size, begin);
	printf("apres flood_fill :\n");
	for (int i = 0; i < size.y; i++)
		printf("  %s\n", tab[i]);
	return (0);
}
