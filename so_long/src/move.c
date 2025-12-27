/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aochi <aochi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/27 17:00:00 by aochi             #+#    #+#             */
/*   Updated: 2024/12/27 17:00:00 by aochi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	sl_print_moves(t_game *game)
{
	ft_putstr_fd("Moves: ", 1);
	ft_putnbr_fd(game->player.moves, 1);
	ft_putstr_fd("\n", 1);
}

static void	sl_win(t_game *game)
{
	game->player.moves++;
	sl_print_moves(game);
	ft_putstr_fd("You won!\n", 1);
	sl_cleanup(game);
	exit(0);
}

void	sl_move(t_game *game, int dx, int dy)
{
	int	nx;
	int	ny;
	char	tile;

	nx = game->player.x + dx;
	ny = game->player.y + dy;
	if (nx < 0 || ny < 0 || nx >= game->map.width
		|| ny >= game->map.height)
		return ;
	tile = game->map.grid[ny][nx];
	if (tile == '1')
		return ;
	if (tile == 'C')
	{
		game->map.collect--;
		game->map.grid[ny][nx] = '0';
	}
	if (tile == 'E' && game->map.collect == 0)
		sl_win(game);
	game->player.x = nx;
	game->player.y = ny;
	game->player.moves++;
	sl_print_moves(game);
	sl_render(game);
}
