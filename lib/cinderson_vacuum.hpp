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

#include "dv_lib/pwm_manager.hpp"

namespace drunk_vacuum
{
class CindersonVacuum
{
public:
	CindersonVacuum(PwmManager& pwm_manager, uint pwm_gpio_, uint enable_gpio);

	void power(float frac) const;

	static constexpr float low_power = 0.3;
	static constexpr float mid_power = 0.5;
	static constexpr float high_power = 0.7;
	static constexpr float max_power = 1;

private:
	static constexpr float max_freq_hz = 18000;
	static constexpr float freq_hz = 1000;
	static constexpr float min_power_frac = 0.1;

	const Pwm pwm_;
	const uint enable_gpio_;
};
} // drunk_vacuum
