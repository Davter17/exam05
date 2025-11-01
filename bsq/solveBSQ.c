#include "bsq.h"

bool square_is_empty(char **map, t_bsq *bsq, int i_start, int j_start){

	if (i_start + bsq->size_max >= bsq->height || j_start + bsq->size_max >= bsq->width)
		return (false);

	for (int i = i_start; i < i_start + bsq->size_max + 1; i++){
		for (int j = j_start; j < j_start + bsq->size_max + 1; j++){
			if (map[i][j] != bsq->empty)
				return (false);
		}
	}
	return (true);
}

char **solve_bsq(char **map, t_bsq *bsq){

	bsq->size_max = 0;
	bsq->i_max = 0;
	bsq->j_max = 0;

	for (int i = 1; i < bsq->height; i++){
		for (int j = 0; j < bsq->width; j++){
			if (map[i][j] == bsq->empty){
				while (square_is_empty(map, bsq, i, j)){
					bsq->size_max = bsq->size_max + 1;
					bsq->i_max = i;
					bsq->j_max = j;
				}
			}
		}
	}
	for (int i = bsq->i_max; i < bsq->i_max + bsq->size_max; i++){
		for (int j = bsq->j_max; j < bsq->j_max + bsq->size_max; j++){
			map[i][j] = bsq->full;
		}
	}
	return (map);
}