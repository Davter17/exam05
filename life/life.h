#ifndef LIFE_H
# define LIFE_H

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <stdbool.h>

typedef struct s_game{
	int width;
	int height;
	int iterations;
	char alive;
	char dead;
	int i;
	int j;
	int draw;
	char **board;
} t_game;


size_t	ft_strlen(char *str);
void	ft_matrix_free(char **matrix);
void	ft_matrix_print(char **matrix);
char 	**ft_matrix_dup(char **matrix);
bool 	init_game(t_game* game, char  **argv);
void 	inicialitaze_game(t_game *game);
int 	count_neighbors(t_game* game, int i, int j);
int 	play(t_game *game);

#endif