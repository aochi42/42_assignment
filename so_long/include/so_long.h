/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aochi <aochi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/27 17:00:00 by aochi             #+#    #+#             */
/*   Updated: 2024/12/27 17:00:00 by aochi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <mlx.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>

# define TILE_SIZE 32
# define BUFFER_SIZE 4096

# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_UP 65362
# define KEY_DOWN 65364
# define KEY_LEFT 65361
# define KEY_RIGHT 65363

typedef struct s_img
{
	void	*img;
	int		w;
	int		h;
}t_img;

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
	int		collect;
	int		exit;
}t_map;

typedef struct s_player
{
	int		x;
	int		y;
	int		moves;
}t_player;

typedef struct s_game
{
	void	*mlx;
	void	*win;
	t_img	wall;
	t_img	floor;
	t_img	player_img;
	t_img	collect;
	t_img	exit;
	t_map	map;
	t_player	player;
}t_game;

size_t	ft_strlen(const char *s);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
char	*ft_strdup(const char *s);
void	*ft_calloc(size_t count, size_t size);
void	*ft_memcpy(void *dst, const void *src, size_t n);
void	ft_bzero(void *s, size_t n);
void	ft_putstr_fd(char *s, int fd);
void	ft_putnbr_fd(int n, int fd);

int		sl_error(char *msg);
void	sl_exit(t_game *game, char *msg);

int		sl_has_ber(char *path);
char	*sl_read_file(char *path);
int		sl_has_empty_line(char *s);
char	**sl_split_lines(char *s, int *height);
void	sl_free_split(char **arr);

void	sl_load_map(t_game *game, char *path);
void	sl_validate_map(t_game *game);
void	sl_check_path(t_game *game);

void	sl_init_game(t_game *game);
void	sl_load_textures(t_game *game);
void	sl_render(t_game *game);

int		sl_key_press(int keycode, t_game *game);
int		sl_close(t_game *game);
void	sl_move(t_game *game, int dx, int dy);

void	sl_cleanup(t_game *game);

#endif
