/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 09:42:48 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/19 10:01:04 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/fractol.h"

static void	set_julia(int ac, char **av, t_mlx_data *data)
{
	if (ac >= 4)
	{
		data->c.r = ft_atof(av[2]);
		data->c.i = ft_atof(av[3]);
	}
	else
	{
		data->c.r = -0.8;
		data->c.i = 0.156;
	}
}

static void	parse(t_mlx_data *data, int ac, char **av)
{
	if (ft_strcmp(av[1], "julia") == 0)
		data->fractal_type = 1;
	else if (ft_strcmp(av[1], "mandelbrot") == 0)
		data->fractal_type = 0;
	else if (ft_strcmp(av[1], "burning") == 0)
		data->fractal_type = 2;
	else
	{
		ft_printf("Unknown fractal: %s\n", av[1]);
		exit(1);
	}
	if (data->fractal_type == 1)
		set_julia(ac, av, data);
}

int	main(int ac, char **av)
{
	t_mlx_data	data;

	if (ac < 2)
	{
		ft_printf("invalid format, shoul'd be : ./fractol <name> [Re] [Im]\n");
		return (1);
	}
	parse(&data, ac, av);
	init_data(&data);
	draw(&data);
	init_hooks(&data);
	mlx_loop(data.mlx_ptr);
}
