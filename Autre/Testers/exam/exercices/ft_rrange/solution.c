#include <stdlib.h>

int	*ft_rrange(int start, int end)
{
	int	len;
	int	*tab;
	int	i;

	len = (end > start ? end - start : start - end) + 1;
	tab = malloc(sizeof(int) * len);
	if (!tab)
		return (NULL);
	i = 0;
	while (i < len)
	{
		tab[i] = end;
		end += (end > start ? -1 : 1);
		i++;
	}
	return (tab);
}
