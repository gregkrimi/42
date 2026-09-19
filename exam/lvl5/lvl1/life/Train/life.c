#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct s_board
{
	int		height;
	int		width;
	int		iteration;
}t_board;

enum	valid_error
{
	valid = 0,
	error = 1
};

enum	pen_down_up
{
	down = 0,
	up = 1
};

enum	alive_dead
{
	alive = 1,
	dead = 0
};

static	void ft_free_board(int ** board, t_board* info_board)
{
	int	i = 0;

	if (board != NULL)
	{
		while (i < info_board->height)
		{
			free(board[i]);
			board[i] = NULL;
			i++;
		}
		free(board);
	}
}

static void	ft_display_board(int** board, t_board* info_board)
{
	int	i = 0;
	int	j = 0;
	
	while (i < info_board->height)
	{
		j = 0;
		while (j < info_board->width)
		{
			if (board[i][j] == dead)
				putchar(' ');
			else if (board[i][j] == alive)
				putchar('O');
			j++;
		}
		putchar('\n');
		i++;
	}
}
static	int	ft_initialisation(t_board* info_board, int** board, int	pen_state, int x, int y)
{
		
		if (x >= info_board->height || x < 0)
			return (error);
		if (y >= info_board->width || y < 0)
			return (error);
		if (pen_state == down)
			(board)[x][y] = alive;
		return (valid);
	
}

static	int	ft_calcul(t_board* info_board ,int** board, int x, int y, int** final_board)
{
	int	count_alive = 0;
	
	
	if (x + 1 < info_board->height && board[x + 1][y] == alive)
		count_alive++;
	if (x - 1 >= 0 && board[x - 1][y] == alive)
		count_alive++;
	if (y + 1 < info_board->width && board[x][y + 1] == alive)
		count_alive++;
	if (y - 1 >= 0 && board[x][y - 1] == alive)
		count_alive++;
	if (x - 1 >= 0 && y - 1 >= 0 && board[x - 1][y - 1] == alive)
		count_alive++;
	if (x - 1 >= 0 && y + 1 < info_board->width && board[x - 1][y + 1] == alive)
		count_alive++;
	if (x + 1 < info_board->height && y - 1 >= 0 && board[x + 1][y - 1] == alive)
		count_alive++;
	if (x + 1 < info_board->height && y + 1 < info_board->width && board[x + 1][y + 1] == alive)
		count_alive++;	
	if (board[x][y] == dead && count_alive == 3)
		final_board[x][y] = alive;
	if (board[x][y] == alive && (count_alive < 2 || count_alive > 3))
		final_board[x][y] = dead;
	return (valid);
	
}

static	int	ft_iterations(t_board* info_board, int** board)
{
	int	i = 0;
	int	x = 0;
	int	y = 0;
	int**	copy_board;
	int		j = 0;
	int	iteration = 0;

	
	while (iteration < info_board->iteration)
	{
		i = 0;
		copy_board = calloc(info_board->height, sizeof(int*));
		if (copy_board == NULL)
			return (error);
		while (i < info_board->height)
		{
			copy_board[i] = calloc(info_board->width, sizeof(int));
			if (copy_board[i] == NULL)
			{
				ft_free_board(copy_board, info_board);
				return (error);
			}
			i++;
		}
		i = 0;
		while (i < info_board->height)
		{
			j = 0;
			while (j < info_board->width)
			{
				copy_board[i][j] = board[i][j];
				j++;
			}
			i++;
		}
		x = 0;
		while (x < info_board->height)
		{
			y = 0;
			while (y < info_board->width)
			{
				ft_calcul(info_board, copy_board, x, y, board);
				y++;
			}
			x++;
		}
		ft_free_board(copy_board, info_board);
		iteration++;
	} 
	return (valid);
}

static	int Ft_get_command(t_board* info_board , int** board)
{
	char	command;
	ssize_t	result;
	int		x = 0;
	int		y = 0;
	int		pen_state = up;

	while ((result = read(0, &command, 1)) > 0)
	{
		if (command == 'w')
			x--;
		else if (command == 's')
			x++;
		else if (command == 'a')
			y--;
		else if (command == 'd')
			y++;
		else if (command == 'x')
			pen_state = !pen_state;
		else 
			continue;
		ft_initialisation(info_board, board, pen_state, x, y);
		
	}
	if (result == -1)
			return (error);
	return (valid);
}

static	int	ft_solve(t_board* info_board)
{
	int**		board;
	int			x = 0;

	board = calloc(info_board->height, sizeof(int*));
	if (board == NULL)
		return (error);
	while (x < info_board->height)
	{
		board[x] = calloc(info_board->width, sizeof(int));
		if (board[x] == NULL)
		{
			ft_free_board(board, info_board);
			return (error);
		}
		x++;
	}
	if (Ft_get_command(info_board, board) == error)
	{
		ft_free_board(board, info_board);
		return (error);
	}
	if (ft_iterations(info_board, board) == error)
	{
		ft_free_board(board, info_board);
		return (error);
	}
	ft_display_board(board, info_board);
	ft_free_board(board, info_board);
	return(valid);
}

int	main(int argc, char** argv)
{
	t_board	info_board;

	if (argc != 4)
	{
		return (error);
	}
	info_board.width = atoi(argv[1]);
	if (info_board.width <= 0)
	{

		return (error);
	}
	info_board.height = atoi(argv[2]);
	if (info_board.height <= 0)
	{
		return (error);
	}
	info_board.iteration = atoi(argv[3]);
	if (info_board.iteration < 0)
	{
		return (error);
	}
	return (ft_solve(&info_board));
}