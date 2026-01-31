#include <stdio.h>
#include <string.h>

#include <stdio.h>

typedef struct node {
    int value;
    struct node *next;
} node;

// À TOI DE JOUER
void replace_value(node *head) {
    // 1. Crée un pointeur temporaire pour parcourir la liste sans perdre 'head'
    // 2. Utilise une boucle (while) pour avancer tant que le pointeur n'est pas NULL
    // 3. Si la valeur actuelle == old_val, remplace-la par new_val
	
	if (!head)
		return;
	head->next = head->next->next;
	while (head)
	{
		printf("head.value = %d\n", head->value);
		head = head->next;  
	}

}

int main(void) {
    node n1, n2, n3, n4;
    node *head = &n1;

    n1.value = 10; n1.next = &n2;
    n2.value = 20; n2.next = &n3;
    n3.value = 10; n3.next = &n4; // On remet un 10 ici
    n4.value = 40; n4.next = NULL;

    printf("Avant : 10 -> 20 -> 10 -> 40\n");

    // APPEL : On veut remplacer tous les 10 par des 99
    replace_value(head);

    // Affichage pour vérifier
    node *it = head;
    printf("Après : ");
    while (it) {
        printf("%d -> ", it->value);
        it = it->next;
    }
    printf("NULL\n");

    return 0;
}