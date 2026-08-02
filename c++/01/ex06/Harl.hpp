// Prevent multiple inclusions of this header in the same source file.
#ifndef HARL_HPP
# define HARL_HPP

# include <iostream>
# include <string>

class Harl
{
	private:
		/*
		 * These methods contain the messages shared with exercise 05.
		 * They remain private because complain() is the public interface used
		 * to select which messages must be displayed.
		 */
		void	debug(void);
		void	info(void);
		void	warning(void);
		void	error(void);
		void	unknown(void);

	public:
		/*
		 * In exercise 06, this function must display the requested level and
		 * every more important level. Its implementation will use a switch.
		 */
		void	complain(std::string level);
};

#endif
