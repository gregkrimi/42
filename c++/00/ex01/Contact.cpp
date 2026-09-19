#include "Contact.hpp"

// Enregistre le prenom du contact.
void	Contact::ft_set_first_name(std::string name)
{
	first_name = name;
}
// Enregistre le nom du contact.
void	Contact::ft_set_last_name(std::string name)
{
	last_name = name;
}
// Enregistre le surnom du contact.
void	Contact::ft_set_nickname(std::string name)
{
	nickname = name;
}
// Enregistre le numero de telephone du contact.
void	Contact::ft_set_phone_number(std::string name)
{
	phone_number = name;
}
// Enregistre le secret du contact.
void	Contact::ft_set_darkest_secret(std::string name)
{
	darkest_secret = name;
}
// Affiche le prenom du contact sans retour a la ligne.
void	Contact::ft_print_first_name(void)
{
	std::cout << first_name;
}
// Affiche le nom du contact sans retour a la ligne.
void	Contact::ft_print_last_name(void)
{
	std::cout << last_name;
}
// Affiche le surnom du contact sans retour a la ligne.
void	Contact::ft_print_nick_name(void)
{
	std::cout << nickname;
}
// Affiche le numero de telephone du contact sans retour a la ligne.
void	Contact::ft_print_phone_number(void)
{
	std::cout << phone_number;
}
// Affiche le secret du contact sans retour a la ligne.
void	Contact::ft_print_darkest_secret(void)
{
	std::cout << darkest_secret;
}
// Retourne le prenom du contact.
std::string Contact::ft_get_first_name(void)
{
	return (first_name);
}
// Retourne le nom du contact.
std::string Contact::ft_get_last_name(void)
{
	return (last_name);
}
// Retourne le surnom du contact.
std::string Contact::ft_get_nickname(void)
{
	return (nickname);
}
// Retourne le numero de telephone du contact.
std::string Contact::ft_get_phone_number(void)
{
	return (phone_number);
}
// Retourne le secret du contact.
std::string Contact::ft_get_darkest_secret(void)
{
	return (darkest_secret);
}
// Raccourcit directement le prenom, le surnom et le nom s'ils depassent 10 caracteres :
// conserve les 9 premiers caracteres et ajoute un point en 10e position.
void Contact::ft_cut_string(void)
{
	if (first_name.length() >= 11)
	{
		first_name[9] = '.';
		first_name.erase(10);
	}
	if (nickname.length() >= 11)
	{
		nickname[9] = '.';
		nickname.erase(10);
	}
	if (last_name.length() >= 11)
	{
		last_name[9] = '.';
		last_name.erase(10);
	}

}
// Considere le contact comme vide lorsque son prenom est vide.
bool Contact::ft_is_empty(void)
{
	return (first_name.empty());
}
