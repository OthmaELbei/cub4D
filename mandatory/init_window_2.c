/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_window_2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oelbied <oelbied@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 09:54:43 by sidrissi          #+#    #+#             */
/*   Updated: 2025/09/17 11:31:20 by oelbied          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	update_position(t_data *data, t_move *mv)
{
	if (mv->move_step != 0)
	{
		mv->new_x += cos(data->player.rotationangle) * mv->move_step;
		mv->new_y += sin(data->player.rotationangle) * mv->move_step;
	}
	if (mv->strafe_step != 0)
	{
		mv->new_x += cos(data->player.rotationangle + M_PI_2)
			* mv->strafe_step;
		mv->new_y += sin(data->player.rotationangle + M_PI_2)
			* mv->strafe_step;
	}
}

void	apply_collision(t_data *data, t_move *mv)
{
	if (!has_wall_at_1337(data, mv->new_x + mv->radius, mv->new_y)
		&& !has_wall_at_1337(data, mv->new_x - mv->radius, mv->new_y)
		&& !has_wall_at_1337(data, mv->new_x, mv->new_y + mv->radius)
		&& !has_wall_at_1337(data, mv->new_x, mv->new_y - mv->radius))
	{
		data->player.x = mv->new_x;
		data->player.y = mv->new_y;
	}
}

void	rotate_player(t_data *data)
{
	if (data->player.turndirection != 0)
	{
		data->player.rotationangle += data->player.turndirection
			* data->player.turnspeed;
		data->player.rotationangle = normalizeAngle(data->player.rotationangle);
	}
}

void	move_player(t_data *data)
{
	t_move	mv;

	mv.move_step = data->player.walkdirection * data->player.walkspeed;
	mv.strafe_step = data->player.strafedirection * data->player.walkspeed;
	mv.new_x = data->player.x;
	mv.new_y = data->player.y;
	mv.radius = TILE_SIZE / 12;
	update_position(data, &mv);
	apply_collision(data, &mv);
	rotate_player(data);
}
