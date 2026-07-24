#include "PhoneBook.hpp"
#include "Contact.hpp"

PhoneBook::PhoneBook()
{
	contact_index = 0;
	contact_count = 0;
}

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
void	ft_print(std::string texte)
{
	std::cout << texte << std::endl;
}
void	ft_print_next_line(void)
{
	std::cout << std::endl;
}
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
bool	PhoneBook::ft_is_empty(void)
{
	return (contact_count == 0);
}
bool	PhoneBook::ft_is_valid_contact(int index)
{
	if (index < 0 || index >= contact_count)
		return (false);
	return (!(contacts[index].ft_is_empty()));
}

int main()
{
	Contact		all_contact[10];
	PhoneBook	rep_juni;
	int			i;
	int			j;
	int			choice;
	int			index;
	std::string	input;
	char		extra;

	i = 0;
	j = 0;
	choice = 0;
	// ask player a choice to add search or exit
	while (choice == 0)
	{
		std::cout << "\nEnter a command [ADD | SEARCH | EXIT]: ";
		if (!(std::getline(std::cin, input)))
		{
			std::cout << std::endl;
			return (0);
		}
		choice = 1;
	


		// if he chose add
		if (input == "ADD")
		{
			input.clear();

			// ask him what is the first name of the contact
			//while(input.empty() && j <= 9)
			//{
				// phonebook full so we starting from zero again to delete older one
				if (j == 9)
					j = 0;
				if (i == 0)
				{
					if (!(ft_ask_player("First name", input)))
						return (0);
					all_contact[j].ft_set_first_name(input);
					i++;
				}
				if (i == 1)
				{
					if (!(ft_ask_player("Last name", input)))
						return (0);
					all_contact[j].ft_set_last_name(input);
					i++;
				}
				if (i == 2)
				{
					if (!(ft_ask_player("Nickname", input)))
						return (0);
					all_contact[j].ft_set_nickname(input);
					i++;
				}
				if (i == 3)
				{
					if (!(ft_ask_player("Phone number", input)))
						return (0);
					all_contact[j].ft_set_phone_number(input);
					i++;
				}
				if (i == 4)
				{
					if (!(ft_ask_player("Darkest secret", input)))
						return (0);
					all_contact[j].ft_set_darkest_secret(input);
					i = 0;
				}
				// add contact to phonebook
				rep_juni.ft_add_contact(all_contact[j]);
				choice = 0;
				j++;
			//}

			
		
		}
		
		// if he chose search
		else if (input == "SEARCH")
		{
			// if no contact at all tell him to add 1 contact  
			if (rep_juni.ft_is_empty())
			{
				ft_print("PhoneBook is empty. Please ADD a contact first.");
				choice = 0;
			}
			// if at leat 1 contact
			else
			{
				input.clear();

				//print contacts column
				rep_juni.ft_print_contact_in_phonebook();

				while(input.empty())
				{
					//ask player if he want to see a contact
					if (!(ft_ask_player("Enter a contact index [0-7]", input)))
						return (0);
					// transfor string to int
					std::stringstream stream(input);
					// verifie que c est un juste un int pas autre chose.
					if (!(stream >> index) || (stream >> extra))
					{
						ft_print("Invalid input. Please enter a number.");
						input.clear();
						continue;
					}
					
					//if the contact he choose is empty tell him to chose again
					if (!(rep_juni.ft_is_valid_contact(index)))
					{
						ft_print("Invalid index. Please choose an existing contact.");
						input.clear();
						continue;
					}
					rep_juni.ft_print_all_informations(index);
					choice = 0;
				}
			}
		}
		
		// if he chose EXIT
		else if (input == "EXIT")
		{
			return (0);
		}
		
		// ignore all other input
		choice = 0;
	}
		


	return(0);
}
