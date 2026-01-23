#include "push_swap.h"
#include "stdio.h"


void ft_free_stack(t_stack **stack)
{
    t_stack *tmp;
    t_stack *current;

    if (!stack || !*stack)
        return;
    current = *stack;
    while (current)
    {
        tmp = current->next; // On garde le suivant en mémoire
        free(current);       // On libère le maillon actuel
        current = tmp;       // On passe au suivant
    }
    *stack = NULL; // On met la tête à NULL par sécurité
}

void	ft_set_target_a(t_stack *a, t_stack *b)
{
	t_stack	*target_n;
	t_stack	*curr_a;
	long	best_match;

	while (b)
	{
		best_match = 2147483648LL; // LONG_MAX
		curr_a = a;
		while (curr_a)
		{
			if (curr_a->value > b->value && curr_a->value < best_match)
			{
				best_match = curr_a->value;
				target_n = curr_a;
			}
			curr_a = curr_a->next;
		}
		// Si b est plus grand que tout le monde dans A, sa cible est le MIN de A
		if (best_match == 2147483648LL)
			b->target_node = ft_find_min_node(a);
		else
			b->target_node = target_n;
		b = b->next;
	}
}

void	ft_init_push_a_to_b(t_stack *a, t_stack *b)
{
	// 1. On met à jour l'index de chaque nœud et on place la médiane
	ft_set_current_pos(a);
	ft_set_current_pos(b);

	// 2. Pour chaque nœud de A, on trouve sa cible idéale dans B
	// (Le plus grand nombre plus petit que lui)
	ft_set_target_b(a, b);

	// 3. On calcule le coût (cost_a et cost_b) pour chaque nœud de A
	// en utilisant les positions et la médiane
	ft_set_cost(&a, &b);

	// 4. On compare tous les coûts pour désigner le nœud "cheapest"
	// celui qui sera marqué avec le flag cheapest = 1
	ft_set_cheapest(a);
}
// Une petite fonction utilitaire pour la valeur absolue
int	ft_abs(int n)
{
	if (n < 0)
		return (-n);
	return (n);
}

void	ft_set_cheapest(t_stack *stack_a)
{
	long	best_value;
	t_stack	*best_node;

	if (!stack_a)
		return ;
	best_value = 2147483647; // LONG_MAX
	best_node = NULL;
	while (stack_a)
	{
		// On remet le flag à 0 pour tout le monde au passage
		stack_a->cheapest = 0;
		// On compare la somme des coûts absolus
		if ((ft_abs(stack_a->cost_a) + ft_abs(stack_a->cost_b)) < best_value)
		{
			best_value = ft_abs(stack_a->cost_a) + ft_abs(stack_a->cost_b);
			best_node = stack_a;
		}
		stack_a = stack_a->next;
	}
	// On marque le grand gagnant
	if (best_node)
		best_node->cheapest = 1;
}
void ft_execute_move(t_stack **a, t_stack **b, int cost_a, int cost_b)
{
    // 1. Rotations doubles vers le haut (si les deux sont positifs)
    while (cost_a > 0 && cost_b > 0)
    {
        ft_rr(a, b);
        cost_a--;
        cost_b--;
    }
    // 2. Rotations doubles vers le bas (si les deux sont négatifs)
    while (cost_a < 0 && cost_b < 0)
    {
        ft_rrr(a, b);
        cost_a++;
        cost_b++;
    }
    // 3. Finir les rotations individuelles de A
    while (cost_a != 0)
    {
        if (cost_a > 0)
            (ft_ra(a), cost_a--);
        else
            (ft_rra(a), cost_a++);
    }
    // 4. Finir les rotations individuelles de B
    while (cost_b != 0)
    {
        if (cost_b > 0)
            (ft_rb(b), cost_b--);
        else
            (ft_rrb(b), cost_b++);
    }
    ft_pb(a, b); // On pousse enfin !
}

void ft_set_cost(t_stack **stack_a, t_stack **stack_b)
{
    int len_a;
    int len_b;
	t_stack *b;
	t_stack *a;

	a = *stack_a;
	b = *stack_b;
	len_a = ft_len_list(stack_a);
	len_b = ft_len_list(stack_b);
    while (a)
    {
        // Coût pour amener l'élément de A en haut
        if ((a)->above_median)
            (a)->cost_a = (a)->pos;
        else
            (a)->cost_a = -(len_a - (a)->pos);

        // Coût pour amener sa cible de B en haut
        // On utilise la position de sa cible (target_pos)
        if ((a)->target_node->above_median)
            (a)->cost_b = (a)->target_node->pos;
        else
            (a)->cost_b = -(len_b - (a)->target_node->pos);
        a = (a)->next;
    }

}
void	ft_put_min_nbr_on_top(t_stack **a , t_stack **b)
{
	t_stack *begin_a;
	t_stack	*min_node;
	if (!a || !*a)
		return;
	min_node = ft_find_min_node(*a);
	while (min_node->pos != 0)
	{
		if (min_node->above_median == 0)
		{
			ft_rra(a);
			ft_set_current_pos(*a);
		}
		else if (min_node->above_median == 1)
		{
			ft_ra(a);
			ft_set_current_pos(*a);
		}
	}
	ft_set_current_pos(*a);
}

t_stack	*ft_find_min_node(t_stack *stack)
{
	long	min;
	t_stack	*min_node;

	if (!stack)
		return (NULL);
	min = 2147483648LL; // Un nombre plus grand que INT_MAX
	min_node = NULL;
	while (stack)
	{
		// Si la valeur actuelle est plus petite que notre min actuel
		if (stack->value < min)
		{
			min = stack->value;
			min_node = stack;
		}
		stack = stack->next;
	}
	return (min_node);
}

t_stack	*ft_find_max_node(t_stack *stack)
{
	long	max;
	t_stack	*max_node;

	if (!stack)
		return (NULL);
	max = -2147483649LL; // Plus petit que le plus petit des INT
	max_node = NULL;
	while (stack)
	{
		if (stack->value > max)
		{
			max = stack->value;
			max_node = stack;
		}
		stack = stack->next;
	}
	return (max_node);
}

void	ft_set_target_b(t_stack *a, t_stack *b)
{
	t_stack	*current_b;
	t_stack	*target_node;
	long	best_match_idx;

	while (a)
	{
		best_match_idx = -2147483649LL; // Plus petit qu'un INT_MIN
		current_b = b;
		while (current_b)
		{
			// Si le nombre en B est plus petit que celui de A
			// ET qu'il est plus grand que ce qu'on a trouvé avant
			if (current_b->value < a->value && current_b->value > best_match_idx)
			{
				best_match_idx = current_b->value;
				target_node = current_b;
			}
			current_b = current_b->next;
		}
		// Si on n'a pas trouvé de nombre plus petit, la cible est le MAX de B
		if (best_match_idx == -2147483649LL)
			a->target_node = ft_find_max_node(b);
		else
			a->target_node = target_node;
		a = a->next;
	}
}

void	ft_set_current_pos(t_stack *stack)
{
	int	i;
	int	median;

	if (!stack)
		return ;
	i = 0;
	// On calcule la médiane une seule fois au début
	median = ft_len_list(&stack) / 2;
	while (stack)
	{
		stack->pos = i;
		// Si l'index i est inférieur ou égal à la médiane
		if (i <= median)
			stack->above_median = 1; // TRUE : on utilisera ra / rb
		else
			stack->above_median = 0; // FALSE : on utilisera rra / rrb
		stack = stack->next;
		i++;
	}
}

void	ft_init_push_b(t_stack **stack_a, t_stack **stack_b)
{
	int	len;

	if (!stack_a ||  !*stack_a)
		return;
	len = ft_len_list(stack_a);
	if (len > 3)
	{
		ft_pb(stack_a, stack_b);
		ft_pb(stack_a, stack_b);
	}
}

int ft_check_push_swap(char **malloc_tab, int argc, int p)
{
	int i;
	int k;

	i = p;
	k = i;
	if (!malloc_tab || !*malloc_tab)
		return (-1);
	if (ft_check_duplicate(malloc_tab, p) == 1)
    {
        ft_putstr_fd("Error\n", 2);
        if (argc == 2)
            ft_free_tab(malloc_tab);
        return (-1);
    }
	while (malloc_tab[i])
	{
		if ((ft_is_str_digit(malloc_tab[i]) == 0) || (ft_is_valid_int(ft_l_atoi(malloc_tab[i]))) == 0)
		{
			if (argc == 2)
				ft_free_tab(malloc_tab);
			return (ft_putstr_fd("Error\n", 2), -1);
		}
		i++;
	}
	return (0);
}

void ft_sort_three(t_stack **head)
{
    t_stack *max_node;

    if (!head || !*head || !(*head)->next)
        return;
    
    // Cas spécifique pour 2 éléments
    if (ft_len_list(head) == 2)
    {
        if ((*head)->value > (*head)->next->value)
            ft_sa(head);
        return;
    }

    // Cas pour 3 éléments : on met le plus grand tout en bas
    max_node = ft_find_max_node(*head);
    if (*head == max_node)
        ft_ra(head);
    else if ((*head)->next == max_node)
        ft_rra(head);
    
    // Maintenant le plus grand est en bas, on vérifie juste les deux premiers
    if ((*head)->value > (*head)->next->value)
        ft_sa(head);
}

void ft_rra(t_stack **a)
{
	ft_reverse_rotate(a);
	write(1, "rra\n", 4);
}

void ft_rrb(t_stack **b)
{
	ft_reverse_rotate(b);
	write(1, "rrb\n", 4);
}

void ft_rrr(t_stack **a, t_stack **b)
{
	ft_reverse_rotate(a);
	ft_reverse_rotate(b);
	write(1, "rrr\n", 4);
}

void ft_reverse_rotate(t_stack **head)
{
	t_stack *last;
	t_stack *alast;
	t_stack *first;

	if (!head || !*head || !(*head)->next)
		return;
	last = *head;
	first = *head;
	while (last->next)
	{
		alast = last;
		last = last->next;
	}
	*head = last;
	(*head)->next = first;
	alast->next = NULL;
}
void ft_rotate(t_stack **head)
{
	t_stack *first;
	t_stack *last;

	if (!head || !*head || !(*head)->next)
		return;
	first = *head;
	last = *head;
	while (last->next)
		last = last->next;
	*head = first->next;
	last->next = first;
	first->next = NULL;
}

void ft_ra(t_stack **a)
{
	ft_rotate(a);
	write(1, "ra\n", 3);
}

void ft_rb(t_stack **b)
{
	ft_rotate(b);
	write(1, "rb\n", 3);
}

void ft_rr(t_stack **a, t_stack **b)
{
	ft_rotate(a);
	ft_rotate(b);
	write(1, "rr\n", 3);
}

void ft_sb(t_stack **src)
{
	t_stack *second;

	if (!src || !*src || !(*src)->next)
		return;
	second = (*src)->next;
	(*src)->next = second->next;
	second->next = *src;
	*src = second;
	write(1, "sb\n", 3);
}

void ft_sa(t_stack **src)
{
	t_stack *second;

	if (!src || !*src || !(*src)->next)
		return;
	second = (*src)->next;
	(*src)->next = second->next;
	second->next = *src;
	*src = second;
	write(1, "sa\n", 3);
}

void ft_pa(t_stack **src, t_stack **dst)
{
	ft_push(dst, src);
	write(1, "pa\n", 3);
}
void ft_pb(t_stack **src, t_stack **dst)
{
	ft_push(src, dst);
	write(1, "pb\n", 3);
}

void ft_push(t_stack **src, t_stack **dst)
{
	t_stack *temp;
	if (!src || !*src)
		return;
	temp = *src;
	*src = (*src)->next;
	temp->next = *dst;
	*dst = temp;
}

void ft_visualize(t_stack *a, t_stack *b)
{
	t_stack *begin_a;
	t_stack *begin_b;

	begin_a = a;
	begin_b = b;
	if (!a && !b)
		return;
	ft_printf("stack a\nindex number target median\n");
	while (a)
	{	
		if (a->target_node)
			ft_printf("[%d] %d ->(%d) |%d| $a = %d $b = %d $$ = %d\n",a->pos, a->value, a->target_node->pos, a->above_median, a->cost_a, a->cost_b, a->cheapest);
		a = a->next;
	}
	ft_printf("stack b\nindex number target median\n");
	while (b)
	{
		ft_printf("[%d] %d ->(udf) |%d|\n",b->pos, b->value, b->above_median);
		b = b->next;
	}
	a = begin_a;
	b = begin_b;
	if (a)
		ft_printf("min number = %d\n",(ft_find_min_node(a))->value);
	return;
}

int ft_len_list(t_stack **head)
{
	t_stack *i;
	int count;

	if (!head)
		return (-1);
	if (!*head)
		return (0);
	i = *head;
	count = 0;
	while (i)
	{
		i = i->next;
		count++;
	}
	return (count);
}

void ft_add_node(t_stack **head, t_stack *new_node)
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

void ft_free(t_stack **head)
{
	t_stack *tmp;

	if (!head || !*head)
		return;
	while (*head)
	{
		tmp = (*head)->next;
		free(*head);
		(*head) = tmp;
	}
	*head = NULL;
	return;
}

t_stack *ft_create_node(int content, t_stack **head)
{
	t_stack *new_node;

	if (!head)
		return NULL;
	new_node = malloc(sizeof(t_stack));
	if (!new_node)
		return (ft_free(head), NULL);
	new_node->value = content;
	new_node->next = NULL;
	return (new_node);
}