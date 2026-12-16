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

#include "dv_lib/encoded_motor.hpp"

#include <hardware/pio.h>
#include <quadrature_encoder.pio.h>

#include <hardware/timer.h>

static auto pio_s = pio0;

namespace drunk_vacuum
{
EncodedMotor::EncodedMotor(l298n& driver, uint channel, uint enc_first_gpio, float reduction_ratio, uint ticks_per_motor_spin)
	: driver_(driver), driver_channel_(channel), enc_a_gpio_(enc_first_gpio), enc_b_gpio_(enc_first_gpio + 1),
		reduction_ratio_(reduction_ratio), ticks_per_motor_spin_(ticks_per_motor_spin)
{
	/* TODO: Handle errors */
	state_machine_ = pio_claim_unused_sm(pio_s, false);
	if (state_machine_ < 0)
		panic("So state machine is free.");

	quadrature_encoder_program_init(pio_s, state_machine_, enc_a_gpio_, 0);
}

void EncodedMotor::load_pio()
{
	/* TODO: Handle errors */
	if (!pio_can_add_program_at_offset(pio_s, &quadrature_encoder_program, 0))
		panic("Cannot add quadrature encoder program at offset 0.");

	pio_add_program_at_offset(pio_s, &quadrature_encoder_program, 0);
}

EncodedMotor EncodedMotor::create_jga25_370_77rpm(l298n& driver, uint channel, uint enc_first_gpio)
{
	return { driver, channel, enc_first_gpio, 78, 11 };
}

void EncodedMotor::flip_read_direction()
{
	count_direction_ *= -1;
}

int32_t EncodedMotor::count() const
{
	return quadrature_encoder_get_count(pio_s, state_machine_) * count_direction_;
}

int32_t EncodedMotor::delta_count()
{
	const int32_t cnt = count();
	const int32_t old_cnt = current_count_;
	current_count_ = cnt;
	last_change_us_ = time_us_64();
	return cnt - old_cnt;
}

float EncodedMotor::revolutions() const
{
	return count_to_revolutions(count());
}

float EncodedMotor::delta_revolutions()
{
	return count_to_revolutions(delta_count());
}

float EncodedMotor::get_rpm()
{
	const uint64_t now = time_us_64();
	const uint64_t prev_time = last_change_us_;
	const uint32_t dt_ms = (now - prev_time) / 1000;

	const float rounds = delta_revolutions();

	return rounds / static_cast<float>(dt_ms);
}

float EncodedMotor::count_to_revolutions(int32_t cnt) const
{
	const float r = 1.0f / reduction_ratio_;
	return ((static_cast<float>(cnt) / static_cast<float>(ticks_per_motor_spin_)) * r) / 4.0f;
}
}
