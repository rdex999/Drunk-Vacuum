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

#include <cfloat>

#include "l29b.hpp"

namespace drunk_vacuum
{
class EncodedMotor
{
public:
	EncodedMotor(l29b& driver, l29b::Channel channel, uint enc_first_gpio, float max_rpm, float reduction_ratio, uint ticks_per_motor_spin);

	static void load_pio();

	static EncodedMotor create_jga25_370_77rpm(l29b& driver, l29b::Channel channel, uint enc_first_gpio);

	void flip_read_direction();

	void tick(uint32_t delta_us);

	[[nodiscard]] int32_t count() const;
	[[nodiscard]] float revolutions() const;
	[[nodiscard]] int32_t delta_count() const;
	[[nodiscard]] float delta_revolutions() const;
	[[nodiscard]] float get_rpm(uint32_t delta_us) const;
	void spin_at_rpm(float rpm);
	void spin_at_duty(float duty);

	[[nodiscard]] float count_to_revolutions(int32_t cnt) const;

private:
	static constexpr float no_rpm_val = FLT_MAX;

	l29b& driver_;
	const l29b::Channel driver_channel_;
	const uint enc_a_gpio_;
	const uint enc_b_gpio_;
	int state_machine_;
	float max_rpm_;
	float reduction_ratio_;
	uint ticks_per_motor_spin_;

	int32_t current_count_ = 0;
	int32_t delta_count_ = 0;
	int32_t count_direction_ = 1;
	float requested_rpm_ = no_rpm_val;

	float integral_error_ = 0;

	void rpm_pi_duty(uint32_t delta_us);
};
}
