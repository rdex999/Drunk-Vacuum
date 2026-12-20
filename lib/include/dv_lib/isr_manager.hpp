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

#include "dv_lib/button.hpp"
#include "dv_lib/hc_sr04.hpp"

namespace drunk_vacuum
{

class IsrManager
{
public:
	IsrManager() = delete;

	static void init(HcSr04* hc_sr04, Button* top_button, Button* bottom_button);
	static void isr(uint gpio, uint32_t event_mask);

private:
	inline static HcSr04* hc_sr04_;
	inline static Button* top_button_;
	inline static Button* bottom_button_;
};
}
