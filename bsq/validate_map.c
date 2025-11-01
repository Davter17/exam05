#include "bsq.h"

bool validate_lengths(char **map, t_bsq *bsq){
	size_t length;
	int i;

	length = ft_strlen(map[1]);
	i = 1;
	while (map[i + 1]){
		if (ft_strlen(map[i]) != length || map[i][length - 1] != '\n')
			return (false);
		i++;
	}
	bsq->width = length - 1;
	bsq->height = i;
	return (true);
}

bool validate_chars(char **map, t_bsq *bsq){
	int i;
	int j;

	if (map[0][2] == map[0][4] || map[0][2] == map[0][6] || map[0][4] == map[0][6])
		return (false);
	bsq->empty = map[0][2];
	bsq->obstacle = map[0][4];
	bsq->full = map[0][6];
	i = 1;
	while (map[i + 1]){
		j = 0;
		while (map[i][j] && map[i][j] != '\n'){
			if (map[i][j] != bsq->empty && map[i][j] != bsq->obstacle)
				return (false);
			j++;
		}
		i++;
	}
	if (map[0][0] != '0' + bsq->height)
		return (false);
	return (true);
}

bool validate_map(char **map, t_bsq *bsq){
	
	if (!validate_lengths(map, bsq))
		return (write(2, "map error\n", 10), false);
	if (bsq->height <= 0 || bsq->width <= 0)
		return (write(2, "map error\n", 10), false);
	if (!validate_chars(map, bsq))
		return (write(2, "map error\n", 10), false);
	return (true);
}