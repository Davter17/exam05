
#ifndef BSQ_H
#define BSQ_H

#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct s_bsq{
	int height;
	int width;
	char empty;
	char obstacle;
	char full;
	int i_max;
	int j_max;
	int size_max;
} 		t_bsq;

size_t	ft_strlen(char *str);
void	ft_matrix_free(char **matrix);
void	ft_matrix_print(char **matrix);
char 	**ft_matrix_dup(char **matrix);

bool 	validate_map(char **map, t_bsq *bsq);
char **solve_bsq(char **map, t_bsq *bsq);

#endif
