#include "bsq.h"
//
char **read_map(char *map_name){
	char **map;
	size_t n;
	int i;
	FILE *file;

	n = 0;
	i = 0;
	if (!map_name)
		file = stdin;
	else
	{
		file = fopen(map_name, "r");
		if (!file)
			return (NULL);
	}
	map = calloc(1000, sizeof(char *));
	if (!map){
		if (file != stdin)
			fclose(file);
		return (NULL);
	}
	i = 0;
	n = 0;
	while ((getline(&map[i], &n, file)) != -1){
		i++;
		n = 0;
	}
	map[i] = NULL;
	if (file != stdin)
		fclose(file);
	return (map);
}

int main(int argc, char **argv){
	char **map;
	t_bsq bsq;
	int i;
	int first;

	/* Si no hay argumentos: leer desde stdin (./a.out < map.txt) */
	if (argc == 1){
		map = read_map(NULL);
		if (!map){
			write(2, "map error\n", 10);
			return (1);
		}
		if (validate_map(map, &bsq)){
			map = solve_bsq(map, &bsq);
			ft_matrix_print(map);
		}
		ft_matrix_free(map);
		return (0);
	}
	
	i = 1;
	first = 1;
	while (i < argc){
		if (!first)
			write(1, "\n", 1);
		first = 0;
		map = read_map(argv[i]);
		if (!map)
		{
			write(2, "map error\n", 10);
			i++;
			continue ;
		}
		if (validate_map(map, &bsq)){
			map = solve_bsq(map, &bsq);
			ft_matrix_print(map);
		}
		ft_matrix_free(map);
		i++;
	}
	return (0);
}
