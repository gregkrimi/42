#include "PhoneBook.hpp"
#include "Contact.hpp"

// Initialise un repertoire vide et place le prochain ajout a l'indice zero.
PhoneBook::PhoneBook()
{
	contact_index = 0;
	contact_count = 0;
}

// Ajoute le contact et sa copie d'affichage, en remplacant le plus ancien si plein.
void PhoneBook::ft_add_contact(Contact new_contact)
{
	
	if (contact_index == 8)
	{
		contact_index = 0;
	}
	contacts[contact_index] = new_contact;
	contacts_display[contact_index] = new_contact;
	contact_index ++;
	contact_count++;
	if (contact_count > 8)
		contact_count = 8;
	

}
// Affiche les contacts en colonnes de dix caracteres avec leur indice.
void PhoneBook::ft_print_contact_in_phonebook(void)
{
	int	i;

	for (i = 0; i < contact_count; i++)
	{
		//index
		std::cout << std::setw(10) << i << "|";
		if (!(contacts_display[i].ft_is_empty()))
		{
			// cut all the strings if too long
			contacts_display[i].ft_cut_string();

			// first name
			std::cout << std::setw(10)
				<< contacts_display[i].ft_get_first_name() << "|";

			// last name
			std::cout << std::setw(10)
				<< contacts_display[i].ft_get_last_name() << "|";

			// nickname
			std::cout << std::setw(10)
				<< contacts_display[i].ft_get_nickname();
		}
		// newline
		std::cout << std::endl;
	}
}
// Demande une saisie non vide et retourne false si la lecture se termine.
bool	ft_ask_player(std::string affichage, std::string &texte)
{
	texte.clear();
	while(texte.empty())
	{
		std::cout << "> " << affichage << ": ";
		if (!(std::getline(std::cin, texte)))
		{
			std::cout << std::endl;
			return (false);
		}
	}
	return (true);
}
// Affiche le texte suivi d'un retour a la ligne.
void	ft_print(std::string texte)
{
	std::cout << texte << std::endl;
}
// Affiche un retour a la ligne.
void	ft_print_next_line(void)
{
	std::cout << std::endl;
}
// Affiche tous les champs du contact choisi, chacun sur sa propre ligne.
void	PhoneBook::ft_print_all_informations(int index)
{
	contacts[index].ft_print_first_name();
	ft_print_next_line();
	contacts[index].ft_print_last_name();
	ft_print_next_line();
	contacts[index].ft_print_nick_name();
	ft_print_next_line();
	contacts[index].ft_print_phone_number();
	ft_print_next_line();
	contacts[index].ft_print_darkest_secret();
	ft_print_next_line();
}
// Indique si le repertoire ne contient aucun contact.
bool	PhoneBook::ft_is_empty(void)
{
	return (contact_count == 0);
}
// Verifie que l'indice correspond a un contact existant et non vide.
bool	PhoneBook::ft_is_valid_contact(int index)
{
	if (index < 0 || index >= contact_count)
		return (false);
	return (!(contacts[index].ft_is_empty()));
}

// Gere les commandes ADD, SEARCH et EXIT du repertoire.
int main()
{
	Contact		new_contact;
	PhoneBook	rep_juni;
	int			index;
	std::string	input;
	char		extra;

	while (true)
	{
		std::cout << "\nEnter a command [ADD | SEARCH | EXIT]: ";
		if (!(std::getline(std::cin, input)))
		{
			std::cout << std::endl;
			return (0);
		}
		if (input == "EXIT")
			return (0);
		else if (input == "ADD")
		{
			// Remplit un contact temporaire, puis l'ajoute une fois complet.
			if (!(ft_ask_player("First name", input)))
				return (0);
			new_contact.ft_set_first_name(input);
			if (!(ft_ask_player("Last name", input)))
				return (0);
			new_contact.ft_set_last_name(input);
			if (!(ft_ask_player("Nickname", input)))
				return (0);
			new_contact.ft_set_nickname(input);
			if (!(ft_ask_player("Phone number", input)))
				return (0);
			new_contact.ft_set_phone_number(input);
			if (!(ft_ask_player("Darkest secret", input)))
				return (0);
			new_contact.ft_set_darkest_secret(input);
			rep_juni.ft_add_contact(new_contact);
		}
		else if (input == "SEARCH")
		{
			if (rep_juni.ft_is_empty())
			{
				ft_print("PhoneBook is empty. Please ADD a contact first.");
				continue;
			}
			rep_juni.ft_print_contact_in_phonebook();
			// Redemande un indice jusqu'a obtenir un contact existant.
			while (true)
			{
				if (!(ft_ask_player("Enter a contact index [0-7]", input)))
					return (0);
				std::stringstream stream(input);

				// Accepte un entier seul, sans autre caractere apres.
				if (!(stream >> index) || (stream >> extra))
				{
					ft_print("Invalid input. Please enter a number.");
					continue;
				}
				if (!(rep_juni.ft_is_valid_contact(index)))
				{
					ft_print("Invalid index. Please choose an existing contact.");
					continue;
				}
				rep_juni.ft_print_all_informations(index);
				break;
			}
		}
	}
	return (0);
}
