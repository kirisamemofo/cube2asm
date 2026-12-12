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

#ifndef CUBE2ASM_SOUND_HPP
#define CUBE2ASM_SOUND_HPP

namespace Cube2Asm
{
	// Sound
	class Sound
	{
	public:
		/*
		 * Sound constructor
		 *
		 * ARGUMENTS:
		 *     filename      - Filename
		 *     driver        - Driver type
		 *     base_offset   - Base offset
		 *     header_offset - Header offset (relative to base offset)
		 *     sfx1_use_fm6  - Use FM6 if sound is SFX type 1
		 *     legacy        - Legacy naming mode
		 */
		Sound(const std::string& filename, const DriverType driver, const int base_offset, const int header_offset,
			const bool sfx1_use_fm6, const bool legacy);

		/*
		 * Sound destructor
		 */
		~Sound();

		/*
		 * Convert sound data to ASM format
		 * 
		 * ARGUMENTS:
		 *     filename - Filename
		 *     prefix   - Label prefix
		 */
		void Convert(const std::string& filename, const std::string& prefix);

	private:
		DriverType m_driver{ DriverType::Invalid };
		SoundType m_type{ SoundType::Invalid };
		unsigned char* m_data{ nullptr };
		int m_data_size{ 0 };
		int m_base_offset{ 0 };
		int m_header_start{ 0 };
		int m_header_end{ 0 };
		bool m_use_fm6{ false };
		bool m_legacy{ false };
		int m_param{ 0 };
		int m_tempo{ 0 };
		int m_channels[CUBE_CHANNEL_COUNT]{ };
		CommandType* m_parse{ nullptr };
	};
}

#endif // CUBE2ASM_SOUND_HPP