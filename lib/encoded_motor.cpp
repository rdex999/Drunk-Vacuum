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

static auto pio_s = pio0;

namespace drunk_vacuum
{
EncodedMotor::EncodedMotor(l298n& driver, uint channel, uint enc_first_gpio)
	: driver_(driver), driver_channel_(channel), enc_a_gpio_(enc_first_gpio), enc_b_gpio_(enc_first_gpio + 1)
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

int32_t EncodedMotor::count() const
{
	return quadrature_encoder_get_count(pio_s, state_machine_);
}

int32_t EncodedMotor::get_change()
{
	const int32_t cnt = count();
	const int32_t old_cnt = current_count_;
	current_count_ = cnt;
	return cnt - old_cnt;
}
}
