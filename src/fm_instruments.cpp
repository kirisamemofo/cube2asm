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
	 * FM instruments constructor
	 *
	 * ARGUMENTS:
	 *     filename - Filename
	 *     count    - Number of FM instruments to convert
	 *     legacy   - Legacy naming mode
	 */
	FmInstruments::FmInstruments(const std::string& filename, const bool legacy)
	{
		this->m_legacy = legacy;
		this->m_data_size = ReadFmInstrumentsFile(filename, this->m_data);
	}

	/*
	 * FM instruments destructor
	 */
	FmInstruments::~FmInstruments()
	{
		if (this->m_data) {
			delete[] this->m_data;
		}
	}

	/*
	 * Convert FM instrument data to ASM format
	 * 
	 * ARGUMENTS:
	 *     filename - Filename
	 */
	void FmInstruments::Convert(const std::string& filename)
	{
		std::ofstream file(filename);
		if (!file.is_open()) {
			throw std::runtime_error("Failed to open \"" + filename + "\" for writing.");
		}

		try {
			file << GetFmInstrumentsStart(this->m_legacy) << "\n\n";
			for (int offset = 0; offset < this->m_data_size; offset += FM_INSTRUMENT_SIZE) {
				file << ConvertFmInstrument(this->m_data, this->m_data_size, offset, offset / FM_INSTRUMENT_SIZE, this->m_legacy) << '\n';
			}
			file.close();
		} catch (std::exception& e) {
			file.close();
			throw std::runtime_error(e.what());
		}
	}
}