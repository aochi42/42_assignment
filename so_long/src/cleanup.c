/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aochi <aochi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/27 17:00:00 by aochi             #+#    #+#             */
/*   Updated: 2024/12/27 17:00:00 by aochi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	sl_destroy_img(t_game *game, t_img *img)
{
	if (game->mlx && img->img)
	{
		mlx_destroy_image(game->mlx, img->img);
		img->img = NULL;
	}
}

void	sl_free_split(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

void	sl_cleanup(t_game *game)
{
	if (!game)
		return ;
	if (game->map.grid)
		sl_free_split(game->map.grid);
	sl_destroy_img(game, &game->wall);
	sl_destroy_img(game, &game->floor);
	sl_destroy_img(game, &game->player_img);
	sl_destroy_img(game, &game->collect);
	sl_destroy_img(game, &game->exit);
	if (game->mlx && game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
}
