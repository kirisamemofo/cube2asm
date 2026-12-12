/*
	Copyright (c) 2026 Devon Artmeier

	Permission to use, copy, modify, and /or distribute this software
	for any purpose with or without fee is hereby granted.

	THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL
	WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIE
	WARRANTIES OF MERCHANTABILITY AND FITNESS.IN NO EVENT SHALL THE
	AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL
	DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR
	PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER
	TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR
	PERFORMANCE OF THIS SOFTWARE.
*/

#include "shared.hpp"

namespace Cube2Asm
{
	/*
	 * Convert value into hex string
	 * 
	 * ARGUMENTS:
	 *     value  - Value to convert
	 *     digits - Number of digits
	 *     style  - Hex number style
	 * RETURNS:
	 *     Converted string
	 */
	std::string GetHex(int value, const unsigned int digits)
	{
		static const char* conv = "0123456789ABCDEF";
	
		std::string str = "";
		if (value < 0) {
			str = "-";
			value = -value;
		}
		for (unsigned int i = digits; i > 0; i--) {
			str += conv[(value >> ((i - 1) * 4)) & 0xF];
		}
		return str;
	}
}