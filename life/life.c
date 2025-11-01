#include "life.h"

size_t	ft_strlen(char *str){
	size_t	len = 0;

	while (str[len])
		len++;
	return (len);
}

void	ft_matrix_free(char **matrix){
	int	i = 0;

	if (!matrix)
		return ;
	while (matrix[i])
	{
		free(matrix[i]);
		i++;
	}
	free(matrix);
}

void	ft_matrix_print(char **matrix){
	int	i = 0;

	while (matrix[i])
	{
		printf("%s\n", matrix[i]);
		i++;
	}
}

char 	**ft_matrix_dup(char **matrix){
	int		i = 0;
	char	**dup;

	while (matrix[i])
		i++;
	dup = calloc(i + 1, sizeof(char *));
	if (!dup)
		return (NULL);
	i = 0;
	while (matrix[i])
	{
		dup[i] = malloc(sizeof(char) * (ft_strlen(matrix[i]) + 1));
		if (!dup[i])
			return (ft_matrix_free(dup), NULL);
		for (size_t j = 0; j <= ft_strlen(matrix[i]); j++)
			dup[i][j] = matrix[i][j];
		i++;
	}
	dup[i] = NULL;
	return (dup);
}

bool 	init_game(t_game* game, char  **argv){
	game->width = atoi(argv[1]);
	game->height = atoi(argv[2]);
	game->iterations = atoi(argv[3]);
	game->alive = 'X';
	game->dead = '_';
	game->draw = 0;
	game->i = 0;
	game->j = 0;
	game->board = calloc(game->height + 1, sizeof(char *));
	if (!game->board)
		return (false);
	for (int i = 0; i < game->height; i++)
	{
		game->board[i] = calloc(game->width + 1, sizeof(char));
		if (!game->board[i])
			return (ft_matrix_free(game->board), false);
		for (int j = 0; j < game->width; j++)
			game->board[i][j] = game->dead;
	}
	return (true);
}


void	inicialitaze_game(t_game *game){
	char c;

	while(read(0, &c, 1) > 0){
		if ((c == 'a') && (game->j -1 >= 0))
			game->j = game->j - 1;
		else if (c == 'd' && (game->j +1 < game->width))
			game->j = game->j + 1;
		else if (c == 'w' && (game->i -1 >= 0))
			game->i = game->i - 1;
		else if (c == 's' && (game->i +1 < game->height))
			game->i = game->i + 1;
		else if (c == 'x')
			game->draw = !game->draw;
		if (game->draw)
			game->board[game->i][game->j] = game->alive;
	}
}

int 	count_neighbors(t_game* game, int i, int j){
	int count = 0;

	for (int x = -1; x <= 1; x++){
		for (int y = -1; y <= 1; y++){
			if (x == 0 && y == 0)
				continue;
			if (i + x < 0 || i + x >= game->height || j + y < 0 || j + y >= game->width)
				continue;
			if (game->board[i + x][j + y] == game->alive)
				count++;
		}
	}
	return count;
}

int 	play(t_game *game){
	
	char **new_board = ft_matrix_dup(game->board);
	if (!new_board)
		return (-1);
	for (int i = 0; i < game->height; i++){
		for (int j = 0; j < game->width; j++){
			int neighbors = count_neighbors(game, i, j);
			if (game->board[i][j] == game->alive){
				if (neighbors != 2 && neighbors != 3)
					new_board[i][j] = game->dead;
			} else {
				if (neighbors == 3)
					new_board[i][j] = game->alive;
			}
		}
	}
	ft_matrix_free(game->board);
	game->board = new_board;
	return (0);
}

int main(int argc, char **argv){
	t_game game;

	if (argc != 4)
		return (1);
	if (!init_game(&game, argv))
		return (1);
	inicialitaze_game(&game);
	for (int iter = 0; iter < game.iterations; iter++){
		if (play(&game) == -1)
			return (ft_matrix_free(game.board), 1);
	}
	ft_matrix_print(game.board);
	ft_matrix_free(game.board);
	return (0);
}
