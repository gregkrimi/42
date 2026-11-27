#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

enum	one_enum
{
	valid = 0,
	error = 1,
	dead = 0,
	alive = 1,
	down = 0,
	up = 1
};



typedef struct s_info_board
{
	int	witdh;
	int	height;
	int	iterations;
}t_info_board;

void	ft_display_board(t_info_board* info_board, int **board)
{
	int	i = 0;
	int	j = 0;

	while (i < info_board->height)
	{
		j = 0;
		while (j < info_board->witdh)
		{
			if (board[i][j] == dead)
				putchar(' ');
			else
				putchar('O');
			j++;
		}
		putchar('\n');
		i++;
	}
}

void	ft_free_board(t_info_board* info_board, int** board)
{
	int	i = 0;
	
	if (board == NULL)
		return;
	while (i < info_board->height)
	{
		free (board[i]);
		board[i] = NULL;
		i++;
	}
	free(board);
	board = NULL;
}

int	ft_create_board(t_info_board* info_board, int*** board)
{
	int	i = 0;

	*board = calloc(info_board->height, sizeof(int*));
	if (*board == NULL)
		return (error);
	while (i < info_board->height)
	{
		(*board)[i] = calloc(info_board->witdh, sizeof(int));
		if ((*board)[i] == NULL)
		{
			ft_free_board(info_board, *board);
			return (error);
		}
		i++;
	}
	return (valid);
}

void	ft_initialise(t_info_board* info_board, int** board, int i, int j, int pen_state)
{
	if ((i >= 0 && i < info_board->height) && (j >= 0 && j < info_board->witdh) && pen_state == down)
		board[i][j] = alive;
}

int	ft_move_pen(t_info_board* info_board, int** board)
{
	int	pen_state = up;
	int	i = 0;
	int	j = 0;
	ssize_t	result;
	char	c;

	while ((result = read(0, &c, 1)) > 0)
	{
		if (c == 'w')
			i--;
		else if (c == 's')
			i++;
		else if (c == 'a')
			j--;
		else if (c == 'd')
			j++;
		else if (c == 'x')
			pen_state = !pen_state;
		else
			continue;
		ft_initialise(info_board, board, i, j, pen_state);
	}
	if (result == -1)
		return (error);
	return (valid);

	
}

int	ft_copy_board(t_info_board* info_board, int** board, int*** tmp)
{
	int	i = 0;
	int	j = 0;

	if (ft_create_board(info_board, tmp) ==  error)
		return (error);
	while (i < info_board->height)
	{
		j = 0;
		while (j < info_board->witdh)
		{
			(*tmp)[i][j] = board[i][j];
			j++;
		}
		i++;
	}
	return (valid);
}

void	ft_calcul(t_info_board* info_board, int** tmp, int** board, int i, int j)
{
	int	count_alive = 0;
	
	if (i + 1 < info_board->height && tmp[i + 1][j] == alive)
		count_alive++;
	if (i - 1 >= 0 && tmp[i - 1][j] == alive)
		count_alive++;
	if (j + 1 < info_board->witdh && tmp[i][j + 1] == alive)
		count_alive++;
	if (j - 1 >= 0 && tmp[i][j - 1] == alive)
		count_alive++;
	if (i + 1 < info_board->height && j + 1 < info_board->witdh && tmp[i + 1][j + 1] == alive)
		count_alive++;
	if (i - 1 >= 0 && j + 1 < info_board->witdh && tmp[i - 1][j + 1] == alive)
		count_alive++;
	if (i + 1 < info_board->height && j - 1 >= 0 && tmp[i + 1][j - 1] == alive)
		count_alive++;
	if (i - 1 >= 0 && j - 1 >= 0 && tmp[i - 1][j - 1] == alive)
		count_alive++;
	if (tmp[i][j] == alive && (count_alive < 2 || count_alive > 3))
		board[i][j] = dead;
	else if (tmp[i][j] == dead && count_alive == 3)
		board[i][j] = alive;
}

int	ft_iterations(t_info_board* info_board, int ** board)
{
	int	i = 0;
	int	j = 0;
	int	iteration = 0;
	int**	tmp = NULL;

	if (info_board->iterations == 0)
		return (valid);
	while (iteration < info_board->iterations)
	{
		i = 0;
		if (ft_copy_board(info_board, board, &tmp) == error)
			return (error);
		while (i < info_board->height)
		{
			j = 0;
			while (j < info_board->witdh)
			{
				ft_calcul(info_board, tmp, board, i, j);
				j++;
			}
			i++;
		}
		ft_free_board(info_board, tmp);
		iteration++;
	}
	return (valid);
}

int	ft_solve(t_info_board* info_board)
{
	int**	board = NULL;

	if (ft_create_board(info_board, &board) == error)
		return (error);
	if (ft_move_pen(info_board, board) == error)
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

int	main(int argc, char **argv)
{
	t_info_board	info_board;
	
	if (argc != 4)
		return (error);
	info_board.witdh = atoi(argv[1]);
	if (info_board.witdh <= 0)
		return (error);
	info_board.height = atoi(argv[2]);
	if (info_board.height <= 0)
		return (error);
	info_board.iterations = atoi(argv[3]);
	if (info_board.iterations < 0)
		return (error);
	if (ft_solve(&info_board) == error)
		return (error);
	return (valid);
}