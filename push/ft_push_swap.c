#include "push_swap.h"
#include "stdio.h"

void ft_push_swap(int argc, char **argv)
{
	t_stack *a;
	t_stack *new_node;
	t_stack *b;
	int i;

	b = NULL;
	i = 0;
	a = NULL;
	while (i < argc)
	{
		new_node = ft_create_node(ft_l_atoi(argv[i]), &a);
		ft_add_node(&a, new_node);
		i++;
	}
	if (argc <= 3)
		ft_sort_three(&a);
	else if (argc > 3)
	{
		ft_init_push_b(&a, &b);
		//ft_visualize(a,b);
		ft_init_push_a_to_b(a, b);
		//ft_visualize(a,b);
	
		while (ft_len_list(&a) > 3)
		{
    		ft_init_push_a_to_b(a, b); // Met à jour pos et cheapest pour TOUTE la pile
    
    	// On cherche celui qui a été marqué 'cheapest'
   			t_stack *tmp = a;
    		while (tmp)
   			{
        	if (tmp->cheapest == 1)
        	{
            	ft_execute_move(&a, &b, tmp->cost_a, tmp->cost_b);
            	break; // On a poussé, on sort de la petite boucle pour tout recalculer
        	}
        	tmp = tmp->next;
    		}
		}
		ft_init_push_a_to_b(a, b);
		ft_sort_three(&a);
		while (b)
		{
    	// 1. On recalcule les positions et les cibles de B vers A
    		ft_set_current_pos(a);
    		ft_set_current_pos(b);
   	 		ft_set_target_a(a, b);
    
  	  // 2. On prépare A : on met la cible du premier élément de B en haut de A
    		t_stack *target = b->target_node;
    		while (a != target)
    		{	
        		if (target->above_median)
            		ft_ra(&a);
        		else
            		ft_rra(&a);
    		}
    // 3. On pousse enfin !
    		ft_pa(&a, &b);
		}
		ft_put_min_nbr_on_top(&a, &b);
	
		//ft_visualize(a,b);
	}
}

int main(int argc, char **argv)
{
	int i;
	char **malloc_tab;
	int count;

	if (argc < 2)
		return (0);
	if (argc == 2)
	{
		count = ft_count_words(argv[1], ' ');
		malloc_tab = ft_split(argv[1], ' ');
		if (!malloc_tab || !malloc_tab[0])
			return (ft_free_tab(malloc_tab), -1);
		i = 0;
	}
	else if (argc > 2)
	{
		count = argc - 1;
		malloc_tab = argv;
		i = 1;
	}
	if (ft_check_push_swap(malloc_tab, argc, i) == 0)
	{
		ft_push_swap(count, malloc_tab + i);
		if (argc == 2) 
			ft_free_tab(malloc_tab);
	}
	return (0);
}
