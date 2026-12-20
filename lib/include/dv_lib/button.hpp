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

#include <cstdint>

#include "dv_lib/types.hpp"

namespace drunk_vacuum
{
class Button
{
public:
	Button(uint gpio);

	/** @returns 0 if not currently pressed, otherwise returns the time its currently held for. */
	[[nodiscard]] uint32_t is_pressed_ms() const;

	/** @returns 0 if the button was not pressed since the last read, otherwise returns the press time in milliseconds. */
	uint32_t read_press_ms();

	void isr(uint32_t event_mask);


private:
	static constexpr uint32_t min_press_duration_us = 40 * 1000;

	const uint gpio_;
	uint32_t press_start_us_ = 0;
	uint32_t press_duration_us_ = 0;
	bool is_pressed_ = false;
};
}
