/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aochi <aochi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/27 17:00:00 by aochi             #+#    #+#             */
/*   Updated: 2024/12/27 17:00:00 by aochi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
		return (sl_error("Usage: ./so_long maps/map.ber"));
	ft_bzero(&game, sizeof(t_game));
	sl_load_map(&game, argv[1]);
	sl_validate_map(&game);
	sl_init_game(&game);
	return (0);
}
