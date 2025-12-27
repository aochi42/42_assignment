/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aochi <aochi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/27 17:00:00 by aochi             #+#    #+#             */
/*   Updated: 2024/12/27 17:00:00 by aochi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	sl_put_img(t_game *game, t_img *img, int x, int y)
{
	mlx_put_image_to_window(game->mlx, game->win,
		img->img, x * TILE_SIZE, y * TILE_SIZE);
}

static void	sl_render_cell(t_game *game, int x, int y)
{
	char	c;

	sl_put_img(game, &game->floor, x, y);
	c = game->map.grid[y][x];
	if (c == '1')
		sl_put_img(game, &game->wall, x, y);
	else if (c == 'C')
		sl_put_img(game, &game->collect, x, y);
	else if (c == 'E')
		sl_put_img(game, &game->exit, x, y);
}

void	sl_render(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			sl_render_cell(game, x, y);
			x++;
		}
		y++;
	}
	sl_put_img(game, &game->player_img, game->player.x, game->player.y);
}
