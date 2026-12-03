#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct s_list	t_list;
struct s_list
{
	int		data;
	t_list	*next;
};
t_list	*sort_list(t_list *lst, int (*cmp)(int, int));
static int	croissant(int a, int b)
{
	return (a <= b);
}
static int	decroissant(int a, int b)
{
	return (a >= b);
}
int	main(int ac, char **av)
{
	t_list	*head = NULL;
	t_list	*n;
	int		desc = ac > 1 && strcmp(av[1], "decroissant") == 0;
	for (int i = ac - 1; i >= 2; i--)
	{
		n = malloc(sizeof(t_list));
		n->data = atoi(av[i]);
		n->next = head;
		head = n;
	}
	printf("ordre %s, liste :", desc ? "decroissant" : "croissant");
	for (n = head; n; n = n->next)
		printf(" %d", n->data);
	head = sort_list(head, desc ? decroissant : croissant);
	printf("\ntriee :");
	for (n = head; n; n = n->next)
		printf(" %d", n->data);
	printf("\n");
	return (0);
}
