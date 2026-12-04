/*
 This file is part of Darling.

 Copyright (C) 2026 Lubos Dolezel

 Darling is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 Darling is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with Darling.  If not, see <http://www.gnu.org/licenses/>.
*/

#include <math.h>

typedef float round_float4 __attribute__((ext_vector_type(4)));

/* What simd_round() calls for four floats. */
round_float4 _simd_round_f4(round_float4 value)
{
	return (round_float4){ roundf(value.x), roundf(value.y), roundf(value.z), roundf(value.w) };
}

/* tan(x * pi) */
double __tanpi(double x)
{
	return tan(fmod(x, 1.0) * M_PI);
}
