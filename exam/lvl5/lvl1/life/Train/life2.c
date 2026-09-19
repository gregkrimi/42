#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


typedef	struct s_info_board
{
	int	height;
	int	width;
	int	iterations;
}t_info_board;


enum	error_valid
{
	valid = 0,
	error = 1
};

enum	pen_down_up
{
	down = 0,
	up = 1
};

enum dead_alive
{
	dead = 0,
	alive = 1
};

void	ft_display_board(t_info_board* info_board, int** board);
void	ft_free_board(t_info_board*	info_board, int** board);

int	ft_copy_board(t_info_board* info_board, int** board, int*** new_board)
{
	int	row = 0;
	int	col = 0;

	*new_board = calloc(info_board->height, sizeof(int*));
	if (*new_board == NULL)
		return (error);
	while (row < info_board->height)
	{
		(*new_board)[row] = calloc(info_board->width, sizeof(int));
		if ((*new_board)[row] == NULL)
		{
			ft_free_board(info_board, *new_board);
			return (error);
		}
		row++;
	}
	row  = 0;
	while (row < info_board->height)
	{
		col = 0;
		while (col < info_board->width)
		{
			(*new_board)[row][col] = board[row][col];
			col++;
		}
		row++;
	}
	return (valid);
}

void		ft_calcul(t_info_board* info_board, int** board, int** tmp_board, int row, int col)
{
	int	count_alive = 0;
	
	if (row + 1 < info_board->height && tmp_board[row + 1][col] == alive)
		count_alive++;
	if ( col + 1 < info_board->width && tmp_board[row][col + 1] == alive)
		count_alive++;
	if (row + 1 < info_board->height && col + 1 < info_board->width && tmp_board[row + 1][col + 1] == alive)
		count_alive++;
	if (row + 1 < info_board->height && col - 1  >= 0 && tmp_board[row + 1][col - 1] == alive)
		count_alive++;
	if (row - 1 >= 0 && tmp_board[row - 1][col] == alive)
		count_alive++;
	if ( col - 1  >= 0 && tmp_board[row][col - 1] == alive)
		count_alive++;
	if (row - 1 >= 0 && col - 1 >= 0 && tmp_board[row - 1][col - 1] == alive)
		count_alive++;
	if (row - 1 >= 0 && col + 1 < info_board->width && tmp_board[row - 1][col + 1] == alive)
		count_alive++;
	if (tmp_board[row][col] == alive && count_alive < 2)
		board[row][col] = dead;
	else if (tmp_board[row][col] == alive && count_alive > 3)
		board[row][col] = dead;
	if (tmp_board[row][col] == dead && count_alive == 3)
		board[row][col] = alive;
}

int	ft_iterations(t_info_board* info_board, int **board)
{
	int	iterations = 0;
	int**	tmp_board = NULL;
	int		row = 0;
	int		col = 0;

	while (iterations < info_board->iterations)
	{
		row = 0;
		if (ft_copy_board(info_board, board, &tmp_board )== error)
			return (error);
		while (row < info_board->height)
		{
			col = 0;
			while (col < info_board->width)
			{
				ft_calcul(info_board, board, tmp_board, row, col);
				col++;
			}
			row++;
		}
		ft_free_board(info_board, tmp_board);
		iterations++;
	}
	return (valid);
}

void		ft_initialise(t_info_board* info_board, int** board, int pen_state, int x, int y)
{
	if (pen_state == down)
	{
		if (x >= 0 && x < info_board->height && y >= 0 && y < info_board->width)
			board[x][y] = alive;
	}
}
int	ft_move_pen(int** board, t_info_board* info_board)
{
	int		result;
	char	c;
	int		x = 0;
	int		y = 0;
	int		pen_state = up;

	while ((result = read(0, &c, 1)) > 0)
	{
		if (c == 'w')
			x--;
		else if (c == 's')
			x++;
		else if (c == 'a')
			y--;
		else if (c == 'd')
			y++;
		else if (c == 'x')
			pen_state = !pen_state;
		else 
			continue;
		ft_initialise(info_board, board, pen_state, x, y);
	}
	if (result == -1)
		return (error);
	return (valid);
}

void	ft_display_board(t_info_board* info_board, int** board)
{
	int	i = 0;
	int	j;

	if (board == NULL)
		return;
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

void	ft_free_board(t_info_board*	info_board, int** board)
{
	 int	i = 0;

	 if (board == NULL)
	 	return;
	 while (i < info_board->height)
	 {
		free(board[i]);
		board[i] = NULL;
		i++;
	 }
	 free(board);
	 board = NULL;
}

int	ft_create_board(t_info_board* info_board, int*** board)
{
	int	x = 0;

	*board = calloc(info_board->height, sizeof(int*));
	if (*board == NULL)
		return (error);
	while (x < info_board->height)
	{
		(*board)[x] = calloc(info_board->width, sizeof(int));
		if ((*board)[x] == NULL)
		{
			ft_free_board(info_board, *board);
			return (error);
		}
		x++;
	}
	return (valid);
}

int	ft_solve(t_info_board*	info_board)
{
	int** board = NULL;

	if (ft_create_board(info_board, &board) == error)
		return (error);
	if (ft_move_pen(board, info_board) == error)
	{
		ft_free_board(info_board, board);
		return (error);
	}
	if (ft_iterations(info_board, board) == error)
	{
		ft_free_board(info_board, board);
		return (error);
	}
	ft_display_board(info_board, board);
	ft_free_board(info_board, board);
	return (valid);
}

int	main(int argc, char**argv)
{
	t_info_board info_board;

	if (argc != 4)
	{
		return (error);
	}
	info_board.width = atoi(argv[1]);
	if (info_board.width <= 0)
		return (error);
	info_board.height = atoi(argv[2]);
	if (info_board.height <= 0)
		return (error);
	info_board.iterations = atoi(argv[3]);
	if (info_board.iterations < 0)
		return (error);
	return (ft_solve(&info_board));
}