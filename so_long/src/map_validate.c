/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aochi <aochi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/27 17:00:00 by aochi             #+#    #+#             */
/*   Updated: 2024/12/27 17:00:00 by aochi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	sl_load_map(t_game *game, char *path)
{
	char	*content;
	size_t	len;

	if (!sl_has_ber(path))
		sl_exit(game, "Map must have .ber extension");
	content = sl_read_file(path);
	if (!content)
		sl_exit(game, "Failed to read map");
	if (sl_has_empty_line(content))
	{
		free(content);
		sl_exit(game, "Map has empty line");
	}
	len = ft_strlen(content);
	if (len > 0 && content[len - 1] == '\n')
		content[len - 1] = '\0';
	game->map.grid = sl_split_lines(content, &game->map.height);
	free(content);
	if (!game->map.grid)
		sl_exit(game, "Map parse failed");
}

static int	sl_set_size(t_game *game)
{
	int	i;
	int	len;

	game->map.width = (int)ft_strlen(game->map.grid[0]);
	if (game->map.width == 0)
		return (0);
	i = 0;
	while (i < game->map.height)
	{
		len = (int)ft_strlen(game->map.grid[i]);
		if (len != game->map.width)
			return (0);
		i++;
	}
	return (1);
}

static int	sl_is_valid_char(char c)
{
	if (c == '0' || c == '1' || c == 'C' || c == 'E' || c == 'P')
		return (1);
	return (0);
}

static int	sl_check_chars(t_game *game)
{
	int	y;
	int	x;
	int	players;

	y = 0;
	players = 0;
	game->map.collect = 0;
	game->map.exit = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (!sl_is_valid_char(game->map.grid[y][x]))
				return (0);
			if (game->map.grid[y][x] == 'P')
			{
				players++;
				game->player.x = x;
				game->player.y = y;
				game->map.grid[y][x] = '0';
			}
			if (game->map.grid[y][x] == 'C')
				game->map.collect++;
			if (game->map.grid[y][x] == 'E')
				game->map.exit++;
			x++;
		}
		y++;
	}
	if (players != 1 || game->map.exit != 1 || game->map.collect < 1)
		return (0);
	return (1);
}

static int	sl_check_walls(t_game *game)
{
	int	i;

	i = 0;
	while (i < game->map.width)
	{
		if (game->map.grid[0][i] != '1')
			return (0);
		if (game->map.grid[game->map.height - 1][i] != '1')
			return (0);
		i++;
	}
	i = 0;
	while (i < game->map.height)
	{
		if (game->map.grid[i][0] != '1')
			return (0);
		if (game->map.grid[i][game->map.width - 1] != '1')
			return (0);
		i++;
	}
	return (1);
}

void	sl_validate_map(t_game *game)
{
	if (!sl_set_size(game))
		sl_exit(game, "Map is not rectangular");
	if (!sl_check_chars(game))
		sl_exit(game, "Invalid map elements");
	if (!sl_check_walls(game))
		sl_exit(game, "Map not closed");
	sl_check_path(game);
}
