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
	Sound::Sound(const std::string& filename, const DriverType driver, const int base_offset, const int header_offset,
		const bool sfx1_use_fm6, const bool legacy)
	{
		if (base_offset < 0 || (base_offset >= 0x2000 && base_offset < 0x8000) || base_offset >= 0x10000) {
			throw std::runtime_error("Base offset is invalid.");
		}

		this->m_driver = driver;
		this->m_base_offset = base_offset;
		this->m_header_start = header_offset;
		this->m_legacy = legacy;

		this->m_data_size = ReadSoundFile(filename, this->m_data, this->m_base_offset);
		this->m_parse = new CommandType[this->m_data_size];
		memset(this->m_parse, 0, this->m_data_size * sizeof(CommandType));

		int channel_offset = 0;
		int channel_start = 0;
		int channel_end = 0;

		switch (this->m_data[this->m_header_start]) {
			case 0:
				this->m_type = SoundType::Music;
				channel_offset = 4;
				channel_start = CUBE_CHANNEL_FM1;
				channel_end = CUBE_CHANNEL_NOISE;
				break;

			case 1:
				this->m_type = SoundType::Sfx1;
				channel_offset = 1;
				channel_start = CUBE_CHANNEL_FM1;
				channel_end = CUBE_CHANNEL_NOISE;
				break;

			case 2:
				this->m_type = SoundType::Sfx2;
				channel_offset = 1;
				channel_start = CUBE_CHANNEL_FM4;
				channel_end = CUBE_CHANNEL_FM6;
				break;

			default:
				throw std::runtime_error("Invalid sound type in file header.");
		}

		this->m_header_end = this->m_header_start + channel_offset + (((channel_end + 1) - channel_start) * 2);
		if (this->m_data_size < this->m_header_end) {
			throw std::runtime_error("File header is too small.");
		}

		if (this->m_type == SoundType::Music) {
			this->m_param = this->m_data[this->m_header_start + 1] | (this->m_data[this->m_header_start + 2] << 8);
			this->m_tempo = this->m_data[this->m_header_start + 3];
		}

		for (int i = channel_start; i <= channel_end; i++) {
			int read_offset = this->m_header_start + ((i - channel_start) * 2) + channel_offset;
			this->m_channels[i] = (this->m_data[read_offset] | (this->m_data[read_offset + 1] << 8));
		}

		if (this->m_driver == DriverType::ShiningForce2) {
			if (this->m_type == SoundType::Music) {
				this->m_use_fm6 = (this->m_param & 0xFF) != 0;
			} else if (this->m_type == SoundType::Sfx1) {
				this->m_use_fm6 = sfx1_use_fm6;
			}
		}
	}

	/*
	 * Sound destructor
	 */
	Sound::~Sound()
	{
		if (this->m_data) {
			delete[] this->m_data;
		}
		if (this->m_parse) {
			delete[] this->m_parse;
		}
	}

	/*
	 * Convert sound data to ASM format
	 * 
	 * ARGUMENTS:
	 *     filename - Filename
	 *     prefix   - Label prefix
	 */
	void Sound::Convert(const std::string& filename, const std::string& prefix)
	{
		static const char* channel_labels[] = {
			"Fm1",
			"Fm2",
			"Fm3",
			"Fm4",
			"Fm5",
			"Fm6",
			"Psg1",
			"Psg2",
			"Psg3",
			"Noise",
			"Dac"
		};

		std::ofstream file(filename);
		if (!file.is_open()) {
			throw std::runtime_error("Failed to open \"" + filename + "\" for writing.");
		}
		CreateLabels();

		try {
			AddLabel(this->m_header_start + this->m_base_offset, prefix + "Start");

			for (int i = 0; i < CUBE_CHANNEL_COUNT; i++) {
				int offset = this->m_channels[i];
				if (offset == 0) {
					continue;
				}
				offset -= this->m_base_offset;
				int start_offset = offset;

				int channel_id = i;
				ChannelType channel_type = GetChannelType(channel_id, this->m_use_fm6);
				if (channel_type == ChannelType::Dac) {
					channel_id = CUBE_CHANNEL_DAC;
				}

				while ((offset < this->m_header_start || offset >= this->m_header_end) && offset >= 0 && offset < this->m_data_size) {
					if (this->m_parse[offset] != CommandType::Unused) {
						break;
					}
					if (offset == start_offset) {
						AddLabel(offset + this->m_base_offset, prefix + channel_labels[channel_id]);
					}
					CommandType command_type = ParseCommandType(this->m_data, this->m_parse, this->m_data_size, offset,
						this->m_base_offset, channel_type, prefix, this->m_legacy);
					if (command_type == CommandType::Stop) {
						break;
					}
				}
			}

			for (int offset = 0; offset < this->m_data_size; offset++) {
				std::string label = GetLabel(offset + this->m_base_offset, false);
				if (label.length() > 0) {
					if (offset > 0) {
						file << '\n';
					}
					file << label << ":\n";
				}

				if (offset >= this->m_header_start && offset < this->m_header_end) {
					file << ConvertHeaderType(this->m_type, this->m_legacy) << '\n';
					if (this->m_type == SoundType::Music) {
						file << ConvertHeaderParam(this->m_param, this->m_driver, this->m_legacy) << '\n';
						file << ConvertHeaderTempo(this->m_tempo, this->m_legacy) << '\n';
					}
					for (int i = 0; i < CUBE_CHANNEL_COUNT; i++) {
						if (this->m_type == SoundType::Sfx2 && (i < CUBE_CHANNEL_FM4 || i > CUBE_CHANNEL_FM6)) {
							continue;
						}
						file << ConvertHeaderChannel(this->m_channels[i], this->m_legacy) << '\n';
					}
					offset = this->m_header_end - 1;
				} else {
					std::string convert = ConvertCommand(this->m_data, this->m_parse, this->m_data_size, offset, this->m_base_offset, this->m_legacy);
					if (convert.length() > 0) {
						file << convert << '\n';
					}
				}
			}

			DeleteLabels();
			file.close();
		} catch (std::exception& e) {
			DeleteLabels();
			file.close();
			throw std::runtime_error(e.what());
		}
	}
}