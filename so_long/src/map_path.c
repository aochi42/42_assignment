/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_path.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aochi <aochi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/27 17:00:00 by aochi             #+#    #+#             */
/*   Updated: 2024/12/27 17:00:00 by aochi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

typedef struct s_queue
{
	int	*data;
	int	head;
	int	tail;
}t_queue;

static char	**sl_copy_map(t_game *game)
{
	char	**cpy;
	int		i;

	cpy = (char **)ft_calloc(game->map.height + 1, sizeof(char *));
	if (!cpy)
		return (NULL);
	i = 0;
	while (i < game->map.height)
	{
		cpy[i] = ft_strdup(game->map.grid[i]);
		if (!cpy[i])
		{
			sl_free_split(cpy);
			return (NULL);
		}
		i++;
	}
	return (cpy);
}

static void	sl_visit(t_queue *q, char **cpy, t_game *game,
		int x, int y, int *found_c, int *found_e)
{
	if (x < 0 || y < 0 || x >= game->map.width || y >= game->map.height)
		return ;
	if (cpy[y][x] == '1')
		return ;
	if (cpy[y][x] == 'C')
		(*found_c)++;
	if (cpy[y][x] == 'E')
		*found_e = 1;
	cpy[y][x] = '1';
	q->data[q->tail] = y * game->map.width + x;
	q->tail++;
}

static void	sl_flood(t_game *game, char **cpy, int *found_c, int *found_e)
{
	t_queue	q;
	int		idx;
	int		x;
	int		y;

	q.data = (int *)ft_calloc(game->map.width * game->map.height, sizeof(int));
	if (!q.data)
		sl_exit(game, "Malloc failed");
	q.head = 0;
	q.tail = 0;
	sl_visit(&q, cpy, game, game->player.x, game->player.y,
		found_c, found_e);
	while (q.head < q.tail)
	{
		idx = q.data[q.head];
		q.head++;
		x = idx % game->map.width;
		y = idx / game->map.width;
		sl_visit(&q, cpy, game, x + 1, y, found_c, found_e);
		sl_visit(&q, cpy, game, x - 1, y, found_c, found_e);
		sl_visit(&q, cpy, game, x, y + 1, found_c, found_e);
		sl_visit(&q, cpy, game, x, y - 1, found_c, found_e);
	}
	free(q.data);
}

void	sl_check_path(t_game *game)
{
	char	**cpy;
	int		found_c;
	int		found_e;

	cpy = sl_copy_map(game);
	if (!cpy)
		sl_exit(game, "Malloc failed");
	found_c = 0;
	found_e = 0;
	sl_flood(game, cpy, &found_c, &found_e);
	sl_free_split(cpy);
	if (found_c != game->map.collect || found_e == 0)
		sl_exit(game, "No valid path");
}
