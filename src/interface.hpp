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
#include "dv_lib/pwm.hpp"
#include "dv_lib/pwm_manager.hpp"

namespace drunk_vacuum
{
class Interface
{
public:
	Interface(PwmManager& pwm_manager, Button& top, Button& bottom);

	enum class Action { none, start, pause, stop, home, reset };

	Action tick();

private:
	static constexpr uint32_t stop_ms = 1 * 1000;
	static constexpr uint32_t reset_ms = 5 * 1000;
	static constexpr uint32_t reset_blink_start_ms = 2 * 1000;
	static constexpr uint32_t reset_led_blink_us = 100 * 1000;

	Button& top_;
	Button& bottom_;
	Pwm led_;
	bool skip_next_ = false;
	bool reset_led_on_ = false;
	uint32_t reset_led_start_us_ = 0;

	Action get_action();
};
} // drunk_vacuum
