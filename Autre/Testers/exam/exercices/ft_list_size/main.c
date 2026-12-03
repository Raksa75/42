#include <stdio.h>
#include <stdlib.h>
typedef struct s_list
{
	struct s_list	*next;
	void			*data;
}	t_list;
int	ft_list_size(t_list *begin_list);
int	main(int ac, char **av)
{
	t_list	*head = NULL;
	t_list	*n;
	for (int i = ac - 1; i >= 1; i--)
	{
		n = malloc(sizeof(t_list));
		n->data = av[i];
		n->next = head;
		head = n;
	}
	printf("liste de %d element%s -> ft_list_size = %d\n", ac - 1, ac > 2 ? "s" : "", ft_list_size(head));
	return (0);
}
