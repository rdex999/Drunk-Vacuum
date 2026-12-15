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
	EncodedMotor(l298n& driver, uint channel, uint enc_first_gpio);

	static void load_pio();

	EncodedMotor create_jga25_370_77rpm();	/* One motor turn has 11 signals */

	[[nodiscard]] int32_t count() const;
	int32_t get_change();

	/* TODO: Add spin() methods by rpm, and a tick() method. */

private:
	l298n& driver_;
	const uint driver_channel_;
	const uint enc_a_gpio_;
	const uint enc_b_gpio_;
	int state_machine_;
	int32_t current_count_ = 0;
};
}
