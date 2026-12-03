#include <stdio.h>
#include <stddef.h>
size_t	ft_strcspn(const char *s, const char *reject);
int	main(int ac, char **av)
{
	char	*s = ac > 1 ? av[1] : "";
	char	*r = ac > 2 ? av[2] : "";
	printf("ft_strcspn(\"%s\", \"%s\") = %zu\n", s, r, ft_strcspn(s, r));
	return (0);
}
