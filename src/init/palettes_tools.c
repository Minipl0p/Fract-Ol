/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   palettes_tools.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 20:00:34 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/18 20:06:03 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	rgb(int r, int g, int b)
{
	return ((r << 16) | (g << 8) | b);
}

int	clamp(int value)
{
	if (value < 0)
		return (0);
	if (value > 255)
		return (255);
	return (value);
}
