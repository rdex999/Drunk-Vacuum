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

#include "l298n.hpp"

namespace drunk_vacuum
{
class EncodedMotor
{
public:
	EncodedMotor(l298n& driver, uint channel, uint enc_first_gpio, float reduction_ratio, uint ticks_per_motor_spin);

	static void load_pio();

	static EncodedMotor create_jga25_370_77rpm(l298n& driver, uint channel, uint enc_first_gpio);

	void flip_read_direction();
	[[nodiscard]] int32_t count() const;
	int32_t delta_count();

	[[nodiscard]] float revolutions() const;
	float delta_revolutions();

	/**
	 * Get the speed of the motor.
	 * @note Uses the delta_count() method.
	 * @return The current speed of the motor in round/sec.
	 */
	float get_rpm();

	[[nodiscard]] float count_to_revolutions(int32_t cnt) const;

private:
	l298n& driver_;
	const uint driver_channel_;
	const uint enc_a_gpio_;
	const uint enc_b_gpio_;
	int state_machine_;
	int32_t current_count_ = 0;
	int32_t count_direction_ = 1;
	uint64_t last_change_us_ = 0;

	float reduction_ratio_;
	uint ticks_per_motor_spin_;
};
}
