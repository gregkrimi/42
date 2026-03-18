#include <stdio.h>
#include <errno.h>
#include <unistd.h>

static int	print_errno_error(void);

char	*build_stars(size_t)

int	write_all(const char *buffer, size_t buff_len)
{
	size_t	written;
	ssize_t	current_write;

	written = 0;
	while (written < buff_len)
	{
		current_write = write(STDOUT_FILENO, buffer + written, buff_len - written);
		if (current_write < 0)
			return (print_errno_error());
		if (current_write == 0)
		{
			errno = EIO;
			return (print_errno_error());
		}
		written += (size_t)current_write;
	}
	return (0);
}

static int	print_errno_error(void)
{
	perror("Error"); // affiche "Error: <message systeme>"
	return (1);
}

int	main(void)
{
	write_all("bonjour", 8);	
	return (0);
}
