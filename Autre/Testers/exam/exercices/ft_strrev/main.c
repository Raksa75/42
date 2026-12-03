#include <stdio.h>
#include <string.h>
char	*ft_strrev(char *str);
int	main(int ac, char **av)
{
	char	buf[2048];
	char	*ret;
	strcpy(buf, ac > 1 ? av[1] : "");
	printf("ft_strrev(\"%s\")", buf);
	ret = ft_strrev(buf);
	printf(" -> \"%s\"\n", buf);
	printf("retour = %s\n", ret == buf ? "str" : "pas str (il faut renvoyer le parametre)");
	return (0);
}
