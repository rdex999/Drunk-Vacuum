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

#include "dv_lib/button.hpp"
#include "global_state.hpp"

namespace drunk_vacuum
{
class Interface
{
public:
	Interface(Button& top, Button& bottom);

	enum class Action { none, start, pause, stop, home, reset };

	Action tick();

private:
	static constexpr uint32_t stop_ms = 1 * 1000;
	static constexpr uint32_t reset_ms = 5 * 1000;

	Button& top_;
	Button& bottom_;
	bool skip_ = false;
};
} // drunk_vacuum
