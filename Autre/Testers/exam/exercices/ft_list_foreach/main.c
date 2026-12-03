#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct s_list
{
	struct s_list	*next;
	void			*data;
}	t_list;
void	ft_list_foreach(t_list *begin_list, void (*f)(void *));
static void	affiche(void *data)
{
	printf("[%s]", (char *)data);
}
static void	majuscule(void *data)
{
	char	*s = data;
	if (s[0] >= 'a' && s[0] <= 'z')
		s[0] -= 32;
}
int	main(int ac, char **av)
{
	t_list	*head = NULL;
	t_list	*n;
	for (int i = ac - 1; i >= 1; i--)
	{
		n = malloc(sizeof(t_list));
		n->data = strdup(av[i]);
		n->next = head;
		head = n;
	}
	printf("affiche chaque element :");
	ft_list_foreach(head, affiche);
	printf("\napres une majuscule sur chaque element :");
	ft_list_foreach(head, majuscule);
	for (n = head; n; n = n->next)
		printf("[%s]", (char *)n->data);
	printf("\n");
	return (0);
}
