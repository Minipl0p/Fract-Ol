/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 15:52:43 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/19 09:56:31 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/fractol.h"

static int	safe_exit(t_mlx_data *data, char *msg)
{
	if (data->img.img_ptr)
		mlx_destroy_image(data->mlx_ptr, data->img.img_ptr);
	if (data->win_ptr)
		mlx_destroy_window(data->mlx_ptr, data->win_ptr);
	if (data->mlx_ptr)
	{
		mlx_destroy_display(data->mlx_ptr);
		free(data->mlx_ptr);
	}
	if (msg)
		ft_printf("Exit due to : %s", msg);
	exit(0);
	return (0);
}

static void	init_mlx(t_mlx_data *data)
{
	data->mlx_ptr = mlx_init();
	if (!data->mlx_ptr)
		safe_exit(data, "mlx_init failed\n");
	data->win_ptr = mlx_new_window(data->mlx_ptr, WIDTH, HEIGHT, "Fract-0l");
	if (!data->win_ptr)
		safe_exit(data, "window failed\n");
	data->img.img_ptr = mlx_new_image(data->mlx_ptr, WIDTH, HEIGHT);
	if (!data->img.img_ptr)
		safe_exit(data, "image failed\n");
	data->img.img_pixels_ptr = mlx_get_data_addr(data->img.img_ptr,
			&data->img.bits_per_pixel, &data->img.line_len, &data->img.endian);
	data->img.h = HEIGHT;
	data->img.w = WIDTH;
}

static void	init_values(t_mlx_data *data)
{
	data->view.zoom = 1.1;
	data->view.center_i = 0.0;
	data->view.center_r = 0.0;
}

static void	init_palettes(t_mlx_data *d)
{
	int	i;

	i = 0;
	while (i < 100)
	{
		d->palette[0][i] = palette_gray(i);
		d->palette[1][i] = palette_red(i);
		d->palette[2][i] = palette_rgb_shift(i);
		d->palette[3][i] = palette_sin(i);
		d->palette[4][i] = palette_cos(i);
		i++;
	}
	d->index_palette = 0;
	d->cur_palette = d->palette[0];
}

void	init_data(t_mlx_data *data)
{
	init_mlx(data);
	init_values(data);
	init_palettes(data);
}
