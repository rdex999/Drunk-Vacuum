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
class HcSr04
{
public:
	HcSr04(uint trig_gpio, uint echo_gpio);

	enum state
	{
		WAITING,
		TIMEOUT,
		NOT_STARTED,
		READY,
	};

	bool start_measure();
	[[nodiscard]] float read_measure_mm() const;
	[[nodiscard]] state get_state() const;

	void echo(uint32_t event_mask);


private:
	// static constexpr uint32_t no_measure_val = UINT32_MAX;
	static constexpr float max_distance_mm = 4 * 100 * 10;
	static constexpr float sound_m_sec = 346.05;	/* At 25 celsius */
	static constexpr float sound_mm_us = (sound_m_sec * 100 * 10) / 1000000.0f;
	static constexpr uint32_t timeout_us = static_cast<uint32_t>(2 * (max_distance_mm / sound_mm_us) + 2000);

	const uint trig_gpio_;
	const uint echo_gpio_;

	volatile uint32_t rise_us_ = 0;
	volatile uint32_t pulse_us_ = 0;
	volatile bool started_ = false;
	volatile bool rise_seen_ = false;
	volatile bool done_ = false;
};
} // drunk_vacuum
