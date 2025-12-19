/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pchazalm <pchazalm@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 15:25:23 by pchazalm          #+#    #+#             */
/*   Updated: 2025/12/19 09:55:41 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include <stdlib.h>
# include <unistd.h>
# include <X11/keysym.h>
# include <math.h>

# include "../libft/libft.h"
# include "../minilibx-linux/mlx.h"

# define WIDTH 1300
# define HEIGHT 1300

typedef unsigned char	byte;

typedef struct s_complex
{
	double	r;
	double	i;
}				t_complex;

typedef struct s_img
{
	void	*img_ptr;
	char	*img_pixels_ptr;
	int		bits_per_pixel;
	int		endian;
	int		line_len;
	int		w;
	int		h;
}				t_img;

typedef struct s_view
{
	double	zoom;
	double	center_r;
	double	center_i;
}				t_view;

typedef struct s_mlx_data
{
	void		*mlx_ptr;
	void		*win_ptr;
	t_img		img;
	t_view		view;
	t_complex	c;
	int			palette[7][100];
	int			*cur_palette;
	int			index_palette;
	int			fractal_type;
}				t_mlx_data;

// Palettes
int			palette_gray(int i);
int			palette_red(int i);
int			palette_rgb_shift(int i);
int			palette_sin(int i);
int			palette_cos(int i);
int			rgb(int r, int g, int b);
int			clamp(int value);

// Interact 
int			close_window(t_mlx_data *data);
void		init_hooks(t_mlx_data *data);
t_complex	pixel_to_complex(int x, int y, t_mlx_data *data);

// Draw
void		draw(t_mlx_data *data);
int			mandelbrot(double cr, double ci, int max);
int			julia(double zr, double zi, double cr, double ci);
int			burning(double cr, double ci, int max_iter);

// Init
void		init_data(t_mlx_data *data);

#endif
