#include "push_swap.h"

int	ft_len_list(t_stack **head)
{
	t_stack *i;
	int	count;

	if (!head)
		return (-1);
	if (!*head)
		return (0);
	i = *head;
	while (i->next)
	{
		i = i->next;
		count++;
	}
	return (count);
}

void	ft_add_node(t_stack **head, t_stack *new_node)
{
	t_stack *i;

	if (!head)
		return;
	if (!*head)
		*head = new_node;
	else
	{
		i = *head;
		while (i->next)
		{
			i = i->next;
		}
		i->next = new_node;
	}
	return;
}



void	ft_free(t_stack **head)
{
	t_stack	*tmp;

	if (!head || !*head)
		return ;
	while (*head)
	{
		tmp = (*head)->next;
		free (*head);
		(*head) = tmp;
	}
	*head = NULL;
	return;
}

t_stack	*ft_create_node(int	content, t_stack **head)
{
	t_stack	*new_node;

	if (!head)
		return NULL;
	 new_node = malloc(sizeof(t_stack));
	 if (!new_node)
	 	return (ft_free(head), NULL); 
	 new_node->value = content;
	 new_node->next = NULL;
	return (new_node);
}

void ft_push_swap(int argc, char **argv)
{
    t_stack *head_node;
	t_stack	*new_node;
	int		i;

	i = 1;
	head_node = NULL;
	while (i < argc)
	{
		new_node = ft_create_node(ft_l_atoi(argv[i]), &head_node);
		ft_add_node(&head_node, new_node);
		i++;
	}
	ft_printf("taille de la liste = %d\n", ft_len_list(&head_node));
	i = 0;
	while (i < argc && head_node)
	{
		ft_printf("node,value de %d = %d\n", i, head_node->value);
		head_node = head_node->next;
		i++;
	}
    

}

int	main(int argc, char **argv)
{
	int i;

	i = 1;
	if (argc >= 2)
	{
		while (i < argc)
		{
			if ((ft_is_str_digit(argv[i]) == 0) || (ft_is_valid_int(ft_l_atoi(argv[i]))) == 0)
				return (ft_putstr_fd("Error\n", 2), -1);
			i++;
		}
		ft_push_swap(argc, argv);
	}
	return (0);
}