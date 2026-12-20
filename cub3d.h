/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rzimaeva <rzimaeva@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/09 19:27:16 by aamroun           #+#    #+#             */
/*   Updated: 2026/12/20 17:18:36 by rzimaeva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "get_next_line.h"
# include "libft.h"
# include "mlx.h"
# include <X11/keysym.h>
# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

# define WIN_WIDTH 1200
# define WIN_HEIGHT 800

# define MOVE_SPEED 3.0
# define ROT_SPEED 2.5
# define WALL_MARGIN 0.2
# define FOV_PLANE 0.66

# define TEX_NO 0
# define TEX_SO 1
# define TEX_WE 2
# define TEX_EA 3

typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_player
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

typedef struct s_keys
{
	int	w;
	int	a;
	int	s;
	int	d;
	int	left;
	int	right;
}	t_keys;

typedef struct s_ray
{
	double	camera_x;
	double	ray_dir_x;
	double	ray_dir_y;
	int		map_x;
	int		map_y;
	double	side_dist_x;
	double	side_dist_y;
	double	delta_dist_x;
	double	delta_dist_y;
	double	real_wall_dist;
	int		step_x;
	int		step_y;
	int		hit;
	int		side;
}	t_ray;

typedef struct s_wall
{
	t_img	*tex;
	int		tex_x;
	int		line_h;
	int		start;
	int		end;
}	t_wall;

// pour initialiser les pointeurs a NULL comme ca on rempli par sur qql chose
// de deja rempli
// les already def c'est juste pour voir si ca a deja ete declare
// (les couleurs sont des int[3], jamais NULL : le flag sert de temoin)
// la 2e partie (screen -> last_time) sert a l'affichage et au raycasting
typedef struct s_game
{
	void		*mlx;
	void		*win;
	char		*no_texture;
	char		*so_texture;
	char		*ea_texture;
	char		*we_texture;
	int			floor_color[3];
	int			ceiling_color[3];
	int			f_already_def;
	int			c_already_def;
	char		**map;
	int			height;
	int			width;
	t_img		screen;
	t_img		tex[4];
	t_player	player;
	t_keys		keys;
	double		last_time;
}	t_game;

/* ===== parsing ===== */

/* errors_check.c */
int		double_def_tex(char *name, char *texture, t_game *game, int fd);
int		double_def_col(char *name, int color, t_game *game, int fd);
void	init_struct(t_game *game);
int		check_textures(t_game *game);
void	check_unknown_id(char *line, t_game *game, int fd);

/* floodfill_utils.c */
int		valid_map_char(char c);
int		character_pos(char c);
int		validate_map(t_game *game);
int		validate_map_lines(t_game *game);

/* floodfill.c */
int		flood_fill(char **grid, t_game *game, int y, int x);
int		find_player(t_game *game, int *py, int *px);
char	**copy_grid(t_game *game);
int		map_closed_verif(t_game *game);

/* free.c */
void	free_grid(char **grid, t_game *game);
void	free_textures(t_game *game);
void	cleanup_parsing(t_game *game, int fd);

/* map_texture_utils.c */
int		parse_texture(char *line, int *i, char **dest, int len);
int		map_exist(int ac, char **av, int *fd);
int		is_map_line(char *line);
void	remove_newline(char *line);

/* map_texture.c */
int		read_map(int fd, t_game *game);

/* parse_rgb.c */
int		parse_rgb_value(char *line, int *i, int *stock);
int		rgb_separator(char *line, int *i, int j);
int		rgb_loop(char *line, t_game *game, int *i, char type);
int		parse_color(char *line, t_game *game);

/* textures_colors.c */
int		textures_p1(char *line, t_game *game, int fd);
int		textures_p2(char *line, t_game *game, int fd);
int		check_colors(char *line, t_game *game, int fd);

/* ===== affichage / raycasting ===== */

/* main.c */
int		init_game(t_game *game);
int		close_game(t_game *game);
int		key_press(int keycode, t_game *game);

/* free_game.c */
void	free_game(t_game *game);
void	exit_error(t_game *game, char *msg);

/* draw.c */
void	put_pixel(t_img *img, int x, int y, int color);
void	draw_column(t_game *game, t_ray *ray, int x);

/* render.c */
int		render(t_game *game);

/* textures.c */
int		load_textures(t_game *game);
int		get_tex_pixel(t_img *tex, int x, int y);
int		rgb_to_int(int rgb[3]);

/* keys.c */
void	set_key(t_keys *keys, int keycode, int value);
int		key_release(int keycode, t_game *game);
int		focus_out(t_game *game);

/* move.c */
void	update_player(t_game *game, double dt);

/* player.c */
void	init_player(t_game *game);

/* raycast.c */
int		is_wall(t_game *game, int x, int y);
void	cast_ray(t_game *game, t_ray *ray, int x);

#endif
