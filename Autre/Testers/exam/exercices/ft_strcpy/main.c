#include <stdio.h>
#include <string.h>
char	*ft_strcpy(char *s1, char *s2);
int	main(int ac, char **av)
{
	char	dest[2048];
	char	*src = ac > 1 ? av[1] : "";
	char	*ret;
	memset(dest, '#', sizeof(dest) - 1);
	dest[sizeof(dest) - 1] = '\0';
	ret = ft_strcpy(dest, src);
	printf("ft_strcpy(dest, \"%s\")\n", src);
	printf("dest   = \"%s\"\n", dest);
	printf("retour = %s\n", ret == dest ? "dest" : "pas dest (il faut renvoyer s1)");
	return (0);
}
