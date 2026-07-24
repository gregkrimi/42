#ifndef CONTACT_HPP
# define CONTACT_HPP

#include <string>
#include <iostream>
#include <iomanip>
#include <sstream>

class Contact
{
private:
	std::string first_name;
	std::string last_name;
	std::string nickname;
	std::string phone_number;
	std::string darkest_secret;

public:
	void ft_set_first_name(std::string name);
	void ft_set_last_name(std::string name);
	void ft_set_nickname(std::string name);
	void ft_set_phone_number(std::string name);
	void ft_set_darkest_secret(std::string name);

	std::string ft_get_first_name(void);
	std::string ft_get_last_name(void);
	std::string ft_get_nickname(void);
	std::string ft_get_phone_number(void);
	std::string ft_get_darkest_secret(void);

	void ft_print_first_name(void);
	void ft_print_last_name(void);
	void ft_print_nick_name(void);
	void ft_print_phone_number(void);
	void ft_print_darkest_secret(void);

	void ft_cut_string(void);
	bool ft_is_empty(void);
};





# endif
