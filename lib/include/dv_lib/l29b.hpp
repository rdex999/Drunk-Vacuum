/*
 * Drunk Vacuum - The cheapest open source and 3d printed robot vacuum.
 * Copyright (C) 2026 David Weizman
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

#include "pwm_manager.hpp"

namespace drunk_vacuum
{
/** l29b - *Both* l298n and l293d drivers. */
class l29b
{
public:
	l29b(PwmManager& pwm_manager, float freq_hz, uint ena_gpio, uint in1_gpio, uint in2_gpio, uint in3_gpio, uint in4_gpio, uint enb_gpio);

	enum Channel { CHANNEL_A, CHANNEL_B };

	void spin_a(float speed_frac) const;
	void spin_b(float speed_frac) const;
	void spin(Channel channel, float speed_frac) const;

	void flip_dir_a();
	void flip_dir_b();

	static constexpr float l298n_freq_hz = 15000;
	static constexpr float l293d_freq_hz = 50;

private:
	static constexpr float min_duty = 0.001;

	const float frequency_hz_;
	bool direction_a = false;
	bool direction_b = false;
	Pwm ena_;
	Pwm enb_;
	uint in1_gpio_;
	uint in2_gpio_;
	uint in3_gpio_;
	uint in4_gpio_;

	void set_direction(Channel channel, bool forward) const;
	void stop(Channel channel) const;
};
}
