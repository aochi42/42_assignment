/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aochi <aochi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/27 17:00:00 by aochi             #+#    #+#             */
/*   Updated: 2024/12/27 17:00:00 by aochi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	sl_load_xpm(t_game *game, t_img *img, char *path)
{
	img->img = mlx_xpm_file_to_image(game->mlx, path, &img->w, &img->h);
	if (!img->img)
		sl_exit(game, "Failed to load texture");
}

void	sl_load_textures(t_game *game)
{
	sl_load_xpm(game, &game->wall, "textures/wall.xpm");
	sl_load_xpm(game, &game->floor, "textures/floor.xpm");
	sl_load_xpm(game, &game->player_img, "textures/player.xpm");
	sl_load_xpm(game, &game->collect, "textures/collect.xpm");
	sl_load_xpm(game, &game->exit, "textures/exit.xpm");
}

void	sl_init_game(t_game *game)
{
	int	win_w;
	int	win_h;

	game->mlx = mlx_init();
	if (!game->mlx)
		sl_exit(game, "mlx init failed");
	win_w = game->map.width * TILE_SIZE;
	win_h = game->map.height * TILE_SIZE;
	game->win = mlx_new_window(game->mlx, win_w, win_h, "so_long");
	if (!game->win)
		sl_exit(game, "mlx window failed");
	sl_load_textures(game);
	sl_render(game);
	mlx_hook(game->win, 2, 1L << 0, sl_key_press, game);
	mlx_hook(game->win, 17, 1L << 17, sl_close, game);
	mlx_loop(game->mlx);
}
