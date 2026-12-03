#include <stdio.h>
#include <stdlib.h>
int	*ft_rrange(int start, int end);
int	main(int ac, char **av)
{
	int	start = ac > 1 ? atoi(av[1]) : 0;
	int	end = ac > 2 ? atoi(av[2]) : 0;
	int	len = abs(end - start) + 1;
	int	*t = ft_rrange(start, end);
	printf("ft_rrange(%d, %d) = {", start, end);
	for (int i = 0; t && i < len; i++)
		printf("%s%d", i ? ", " : "", t[i]);
	printf("}%s\n", t ? "" : " (NULL)");
	free(t);
	return (0);
}
