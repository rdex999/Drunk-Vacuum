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

#include "interface.hpp"

namespace drunk_vacuum
{
Interface::Interface(Button& top, Button& bottom)
	: top_(top), bottom_(bottom)
{
}

Interface::Action Interface::tick(bool cleaning)
{
	const uint32_t top_ms = top_.read_press_ms();
	const uint32_t bottom_ms = bottom_.read_press_ms();

	if (skip_ && (top_ms > 0 || bottom_ms > 0))
	{
		skip_ = false;
		return none;
	}

	if (top_ms >= reset_ms && bottom_ms >= reset_ms)
		return reset;

	if ((top_ms >= reset_ms && bottom_.is_pressed_ms() >= reset_ms) || (bottom_ms >= reset_ms && top_.is_pressed_ms() >= reset_ms))
	{
		skip_ = true;
		return reset;
	}

	if (top_ms > 0 && bottom_ms > 0)
		return none;

	if (bottom_ms > 0)
		return home;

	if (cleaning)
	{
		if (top_ms >= stop_ms)
			return stop;

		if (top_ms > 0)
			return pause;
	}
	else
	{
		if (top_ms > 0)
			return start;
	}

	return none;
}
} // drunk_vacuum