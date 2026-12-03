#include <unistd.h>

static int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

int	main(int ac, char **av)
{
	int	end;
	int	start;

	if (ac == 2)
	{
		end = 0;
		while (av[1][end])
			end++;
		while (end > 0 && is_space(av[1][end - 1]))
			end--;
		start = end;
		while (start > 0 && !is_space(av[1][start - 1]))
			start--;
		write(1, av[1] + start, end - start);
	}
	write(1, "\n", 1);
	return (0);
}
