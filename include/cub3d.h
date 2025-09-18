/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oelbied <oelbied@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 15:43:37 by sidrissi          #+#    #+#             */
/*   Updated: 2025/09/18 15:26:59 by oelbied          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
#define CUB3D_H

#include "mlx.h"

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 1
#endif

#define TILE_SIZE 32


#define NORTH_COLOR 0x00FF0000 // Red
#define SOUTH_COLOR 0x0000FF00 // Green
#define WEST_COLOR  0x000000FF // Blue
#define EAST_COLOR  0x00FFFF00 // Yellow
#define CEILING_COLOR 0x0087CEEB // Light Sky Blue
#define FLOOR_COLOR 0x00808080 // Grey

// FIXED: Using fixed window size as requested


#include <unistd.h>
#include <limits.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <float.h>


#define WIDTH 1000
#define HEIGHT 1200
#define FOV_ANGLE 60 * (M_PI / 180)
#define NUM_RAYS (WIDTH)


/* ============== START Move Player (init_window.c) ================*/
typedef struct s_move
{
	float	move_step;
	float	strafe_step;
	float	new_x;
	float	new_y;
	float	radius;
}	t_move;
/* ============== END Move Player (init_window.c)  ================*/


/*============= START (Execution [RECASTING - PROJECTION]) ===================*/

/* ============ START (Reacsting) ======== */
typedef struct s_ray
{
	float   rayangle;
	float   wallhitx;
	float   wallhity;
	float   distance;
	int     wasHitVertical;
	int     isRayFacingDown;
	int     isRayFacingUp;
	int     isRayFacingRight;
	int     isRayFacingLeft;
} t_ray;

typedef struct s_ray_params
{
	float yintercept;
	float xintercept;
	float ystep;
	float xstep;
} t_ray_params;

typedef struct s_hit
{
	float dist;
	float x;
	float y;
} t_hit;
/* ============ END (Reacsting) ======== */

typedef struct s_img
{
	void *img_ptr;
	char *addr;
	int bpp;
	int line_len;
	int endian;
	int width;
	int height;
} t_img;

/* ============ START (INIT-WINDOW.C) ======== */
typedef struct s_player
{
	float x;
	float y;
	float radius;
	float turndirection;
	float walkdirection;
	float strafedirection;
	float rotationangle;
	float walkspeed;
	float turnspeed;
} t_player;
/* ============ END (INIT-WINDOW.C) ======== */


/*============= END (Execution [RECASTING - PROJECTION]) ===================*/




/*====================== START (PARSING) =====================================*/
typedef struct s_vmap
{
	char *path;
	char *str;
	char *color;
	char *north;
	char *south;
	char *west;
	char *east;
	char *floor;
	char *ceil;
	int n_floor;
	int n_ceil;

	// second_map
	char	*_join_map_lines;// should free()

	 // **NEW:** Add a struct for each texture image
	t_img	north_img;
	t_img	south_img;
	t_img	west_img;
	t_img	east_img;
}	t_vmap;


typedef struct s_data
{
	void *win_ptr;
	void *mlx_ptr;
	char **map;
	int map_width;
	int map_height;
	t_img img;
		t_img ani;
	t_img wall;
	t_vmap v_map;
	t_player player;
	t_ray rays[NUM_RAYS];
} t_data;
/* ================= END (PARSING) ========================================*/





typedef struct s_value
{
	t_data *data;
	int wallstripheightjplane;
	int *i;
	int *y;
	int wallbottompixel;
	int texx;
	t_img *tex;
} t_value;
typedef struct s_decstr
{
	int i;
	int wallstripheightjplane;
	int walltoppixel;
	int wallbottompixel;
	int texx;
	int y;
	t_img *tex;
	t_value	v;
} t_decstr;

/*=============get_next_line (Start)==========================*/
char	*get_next_line(int fd);

char	*read_file(int fd, char *left_over, char *buffer);
char	*extr_line(char *line);
char	*ft_left_over(char *line);
/*=============get_next_line (End)============================*/

/*=============libft (Start)============================*/
void	ft_putstr_fd(char *s, int fd);
int		ft_strlen(const char *s);
char	*ft_strdup(char *s1);
char	*ft_substr(char *s, unsigned int start, size_t len);
char	*ft_strjoin(char *s1, char *s2);
size_t	ft_strlcpy(char *dst, const char *src, size_t size);
char	*ft_strchr(char *s, char c);
char	**ft_split(char const *s, char *sep);
void	free_2d_array(char **arr);
int		ft_count_2d_array(char **arr);
void	*ft_memset(void *b, int c, size_t len);
int		ft_strcmp(char *s1, char *s2);
long	ft_atoi(char *str);
int		ft_isdigit(int c);
char 	*ft_strtrim(char *s1, char *set);
char	*ft_strtrim_end(char *s1, char *set);
char	*ft_strstr(char *str, char *to_find);
/*=============libft (End)============================*/

/*=============Parsing (End)============================*/
int ft_parsing(char *map, t_data *data);
int		check_extention(char *map);
int check_first_part(int fd, int count, t_data *data);

int	check_line(t_data *data, char *line, int *count);
int check_v_path(char *str, char *path);
int check_v_color(char *color, char *path, t_data *data);
int check_comma(char *path);
int check_number(char *color, char *path, t_data *data);
int check_res(char **res);
int check_element(char *str);
char	*get_word(char *line, int count);
int	check_extention(char *map);

void free_v_map(t_vmap *v_map);
int index_end(char *line);
int index_start(char *line);

int p_player(char c);
int ft_0_1_map(int c);
int store_map(t_data *data, char *line, int fd, int *flag);
int check_map_line(char *line, int fd, int *flag);
int	check_map_line_2(char *line, int fd);

int fd_player(char p);
int found_player(char **_2darray);
char **check_map(char **map);
void free_all(t_data *data);
/*=============Parsing (Start)============================*/
int	ft_tchklast_laine(char *line, char *lineTow, char *linThre);
int	ft_tcheck_ziro(int lin, int i, int li, char *lineTow);
int	chick_all_line(char *str);
int	tchk_fixsed_mapp(char **maps, int contLaien, int j, int i);
/*============= INIT_WINDOW (Start)============================*/
int		init_window(t_data *data);
void	move_player(t_data *data);
void	cleanup(t_data *data);
void	handle_event(t_data *data);
/*============= INIT_WINDOW (End)============================*/

/*============= Recasting (Start)============================*/
float	normalizeAngle(float angle);
int		castRay(t_data *data, int columId, float rayangle);
void	castAllRays(t_data *data);
float	distanceBetweenPoints(float x1, float y1, float x2, float y2);
int		has_wall_at(t_data *data, float x, float y);
/*============= Recasting (End)============================*/


/*============= PROJECTION (Start)============================*/
void	project_wall(t_data *data);
void	my_mlx_pixel_put(t_data *data, int x, int y, int color);
/*============= PROJECTION (End)============================*/

/*============= TEXTURE (START)============================*/
int		load_textures(t_data *data);
unsigned int get_pixel_color(t_img *img, int x, int y);
int	put_image(t_data *data);
int	put_addr(t_data *data);
int	load_textures(t_data *data);
void	tchck_vertecal_presontal(t_img **tex, t_data *data, int *i);
int	tcheck_ofset(t_data *data, int *i, t_img *tex);
void	print_ceil(t_data *data, int *i, int *y, int walltoppixel);
void	print_floor(t_data *data, int *i, int *y);
int	calcul_hite_wall(t_data *data, int *i);
/*============= TEXTURE (END)============================*/
unsigned int	get_pixel_color(t_img *img, int x, int y);
void	my_mlx_pixel_put(t_data *data, int x, int y, int color);
/*============= HELPER-FUNCTION (START)============================*/
int has_wall_at_1337(t_data *data, float x, float y);
int ft_start(t_data *data);
void free_2d_array(char **arr);
void free_all(t_data *data);
char **men();
/*============= HELPER-FUNCTION (END)============================*/
#endif