#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct s_list
{
	struct s_list	*next;
	void			*data;
}	t_list;
void	ft_list_remove_if(t_list **begin_list, void *data_ref, int (*cmp)());
int	main(int ac, char **av)
{
	t_list	*head = NULL;
	t_list	*n;
	char	*ref = ac > 1 ? av[1] : "";
	for (int i = ac - 1; i >= 2; i--)
	{
		n = malloc(sizeof(t_list));
		n->data = strdup(av[i]);
		n->next = head;
		head = n;
	}
	printf("liste :");
	for (n = head; n; n = n->next)
		printf(" [%s]", (char *)n->data);
	printf("\nft_list_remove_if(&liste, \"%s\", strcmp)\nreste :", ref);
	ft_list_remove_if(&head, ref, strcmp);
	for (n = head; n; n = n->next)
		printf(" [%s]", (char *)n->data);
	printf("\n");
	return (0);
}
