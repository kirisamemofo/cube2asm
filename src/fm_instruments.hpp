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

#ifndef CUBE2ASM_FM_INSTRUMENTS_HPP
#define CUBE2ASM_FM_INSTRUMENTS_HPP

namespace Cube2Asm
{
	// FM instruments
	class FmInstruments
	{
	public:
		/*
		 * FM instruments constructor
		 *
		 * ARGUMENTS:
		 *     filename - Filename
		 *     legacy   - Legacy naming mode
		 */
		FmInstruments(const std::string& filename, const bool legacy);

		/*
		 * FM instruments destructor
		 */
		~FmInstruments();

		/*
		 * Convert FM instrument data to ASM format
		 * 
		 * ARGUMENTS:
		 *     filename - Filename
		 */
		void Convert(const std::string& filename);

	private:
		unsigned char* m_data{ nullptr };
		int m_data_size{ 0 };
		bool m_legacy{ false };
	};
}

#endif // CUBE2ASM_FM_INSTRUMENTS_HPP