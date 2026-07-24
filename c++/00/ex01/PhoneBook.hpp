#ifndef PHONEBOOK_HPP
# define PHONEBOOK_HPP

#include "Contact.hpp"

class PhoneBook
{
private:
	int	contact_index;
	int	contact_count;
	Contact contacts[8];
	Contact contacts_display[8];
	
public:
	PhoneBook();
	void ft_add_contact(Contact new_contact);
	void ft_print_contact_in_phonebook(void);
	void ft_print_all_informations(int index);
	bool ft_is_empty(void);
	bool ft_is_valid_contact(int index);
};



#endif
