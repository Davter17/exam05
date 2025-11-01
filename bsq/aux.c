#include "bsq.h"

size_t	ft_strlen(char *str){
	int	i;
	
	i = 0;
	while (str[i])
		i++;
	return (i);
}


void	ft_matrix_free(char **matrix){
	int i;

	i = 0;
	while (matrix[i])
	{
		free(matrix[i]);
		i++;
	}
	free(matrix);
}

void	ft_matrix_print(char **matrix){
	int i;

	i = 0;
	while (matrix[i])
	{
		for (size_t j = 0; j < ft_strlen(matrix[i]); j++)
			putchar(matrix[i][j]);
		i++;
	}
}
