#include "Contact.hpp"

void	Contact::ft_set_first_name(std::string name)
{
	first_name = name;
}
void	Contact::ft_set_last_name(std::string name)
{
	last_name = name;
}
void	Contact::ft_set_nickname(std::string name)
{
	nickname = name;
}
void	Contact::ft_set_phone_number(std::string name)
{
	phone_number = name;
}
void	Contact::ft_set_darkest_secret(std::string name)
{
	darkest_secret = name;
}
void	Contact::ft_print_first_name(void)
{
	std::cout << first_name;
}
void	Contact::ft_print_last_name(void)
{
	std::cout << last_name;
}
void	Contact::ft_print_nick_name(void)
{
	std::cout << nickname;
}
void	Contact::ft_print_phone_number(void)
{
	std::cout << phone_number;
}
void	Contact::ft_print_darkest_secret(void)
{
	std::cout << darkest_secret;
}
std::string Contact::ft_get_first_name(void)
{
	return (first_name);
}
std::string Contact::ft_get_last_name(void)
{
	return (last_name);
}
std::string Contact::ft_get_nickname(void)
{
	return (nickname);
}
std::string Contact::ft_get_phone_number(void)
{
	return (phone_number);
}
std::string Contact::ft_get_darkest_secret(void)
{
	return (darkest_secret);
}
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
bool Contact::ft_is_empty(void)
{
	return (first_name.empty());
}
