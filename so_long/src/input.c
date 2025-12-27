/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aochi <aochi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/27 17:00:00 by aochi             #+#    #+#             */
/*   Updated: 2024/12/27 17:00:00 by aochi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	sl_close(t_game *game)
{
	sl_cleanup(game);
	exit(0);
	return (0);
}

int	sl_key_press(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		sl_close(game);
	else if (keycode == KEY_W || keycode == KEY_UP)
		sl_move(game, 0, -1);
	else if (keycode == KEY_S || keycode == KEY_DOWN)
		sl_move(game, 0, 1);
	else if (keycode == KEY_A || keycode == KEY_LEFT)
		sl_move(game, -1, 0);
	else if (keycode == KEY_D || keycode == KEY_RIGHT)
		sl_move(game, 1, 0);
	return (0);
}
