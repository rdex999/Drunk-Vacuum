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

#include <iostream>

#include "pwm.hpp"

namespace drunk_vacuum
{
struct Slice
{
	static constexpr float free_slice_divider = -1;

	float divider = free_slice_divider;
	bool channel_free[2] {true, true};
};

class PwmManager
{
public:
	Pwm allocate(uint gpio, float freq_hz, float duty);

private:
	Slice slices_[8] {};

	static float best_divider(float freq_hz);
	static uint32_t calc_wrap(float divider, float freq_hz);
};
}
