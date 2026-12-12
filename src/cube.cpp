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

/*
 * Command argument converter lambda
 *
 * ARGUMENTS:
 *     data        - Data buffer
 *     parse       - Parse buffer
 *     size        - Buffer size
 *     offset      - Buffer offset
 *     base_offset - Base offset
 * RETURNS:
 *     Converted string
 */
#define CUBE_ARG_CONVERT [](const unsigned char* data, CommandType* parse, const int size, const int offset, \
	const int base_offset, const bool legacy) -> std::string

namespace Cube2Asm
{
	// Commands
	static CommandInfo commands[] = {
		{
			"cubeNote", "cNote",
			CommandType::FmNote, 1,
			CUBE_ARG_CONVERT {
				return ConvertNote(data[offset], ChannelType::Fm, legacy);
			},
			CommandAllow::Yes, CommandAllow::No, CommandAllow::No, CommandAllow::No,
			{
				{ 0xFF, 0x00, 0x7F },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeNote", "cNote",
			CommandType::DacNote, 1,
			CUBE_ARG_CONVERT {
				return ConvertNote(data[offset], ChannelType::Dac, legacy);
			},
			CommandAllow::No, CommandAllow::Yes, CommandAllow::No, CommandAllow::No,
			{
				{ 0xFF, 0x00, 0x7F },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeNote", "cNote",
			CommandType::PsgNote, 1,
			CUBE_ARG_CONVERT {
				return ConvertNote(data[offset], ChannelType::Psg, legacy);
			},
			CommandAllow::No, CommandAllow::No, CommandAllow::Yes, CommandAllow::No,
			{
				{ 0xFF, 0x00, 0x7F },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeNote", "cNote",
			CommandType::NoiseNote, 1,
			CUBE_ARG_CONVERT {
				return ConvertNote(data[offset], ChannelType::Noise, legacy);
			},
			CommandAllow::No, CommandAllow::No, CommandAllow::No, CommandAllow::Yes,
			{
				{ 0xFF, 0x00, 0x7F },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeNoteLength", "cNote",
			CommandType::FmNoteLength, 2,
			CUBE_ARG_CONVERT {
				return ConvertNote(data[offset] & 0x7F, ChannelType::Fm, legacy) + ", " +
					std::to_string(data[offset + 1]);
			},
			CommandAllow::Yes, CommandAllow::No, CommandAllow::No, CommandAllow::No,
			{
				{ 0xFF, 0x80, 0xF7 },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeNoteLength", "cNote",
			CommandType::DacNoteLength, 2,
			CUBE_ARG_CONVERT {
				return ConvertNote(data[offset] & 0x7F, ChannelType::Dac, legacy) + ", " +
					std::to_string(data[offset + 1]);
			},
			CommandAllow::No, CommandAllow::Yes, CommandAllow::No, CommandAllow::No,
			{
				{ 0xFF, 0x80, 0xF7 },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeNoteLength", "cNote",
			CommandType::PsgNoteLength, 2,
			CUBE_ARG_CONVERT {
				return ConvertNote(data[offset] & 0x7F, ChannelType::Psg, legacy) + ", " +
					std::to_string(data[offset + 1]);
			},
			CommandAllow::No, CommandAllow::No, CommandAllow::Yes, CommandAllow::No,
			{
				{ 0xFF, 0x80, 0xF7 },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeNoteLength", "cNote",
			CommandType::NoiseNoteLength, 2,
			CUBE_ARG_CONVERT {
				return ConvertNote(data[offset] & 0x7F, ChannelType::Noise, legacy) + ", " +
					std::to_string(data[offset + 1]);
			},
			CommandAllow::No, CommandAllow::No, CommandAllow::No, CommandAllow::Yes,
			{
				{ 0xFF, 0x80, 0xF7 },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeLoopStart", "cLoopStart",
			CommandType::LoopStart, 2,
			nullptr,
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xF8, 0xF8 },
				{ 0xE0, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeVoltaStart", "cVoltaLoop",
			CommandType::VoltaStart, 2,
			nullptr,
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xF8, 0xF8 },
				{ 0xE0, 0x20, 0x20 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeVolta1", "cVoltaSect1",
			CommandType::Volta1, 2,
			nullptr,
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xF8, 0xF8 },
				{ 0xE0, 0x40, 0x40 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeVolta2", "cVoltaSect2",
			CommandType::Volta2, 2,
			nullptr,
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xF8, 0xF8 },
				{ 0xE0, 0x60, 0x60 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeVolta3", "cVoltaSect3",
			CommandType::Volta3, 2,
			nullptr,
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xF8, 0xF8 },
				{ 0xE0, 0x80, 0x80 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeVoltaEnd", "cVoltaSectEnd",
			CommandType::VoltaEnd, 2,
			nullptr,
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xF8, 0xF8 },
				{ 0xE1, 0xA0, 0xA0 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeLoopEnd", "cLoopEnd",
			CommandType::LoopEnd, 2,
			nullptr,
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xF8, 0xF8 },
				{ 0xE1, 0xA1, 0xA1 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeRepeatStart", "cLoopCnt",
			CommandType::RepeatStart, 2,
			CUBE_ARG_CONVERT {
				return std::to_string(data[offset + 1] & 0x1F);
			},
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xF8, 0xF8 },
				{ 0xE0, 0xC0, 0xC0 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeRepeatEnd", "cLoopCntEnd",
			CommandType::RepeatEnd, 2,
			nullptr,
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xF8, 0xF8 },
				{ 0xE0, 0xE0, 0xE0 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeNoteShift", "cNoteShift",
			CommandType::NoteShift, 2,
			CUBE_ARG_CONVERT {
				if (legacy) {
					return std::to_string((data[offset + 1] >> 7) & 1) + ", " + 
						std::to_string((data[offset + 1] >> 4) & 7) + ", " +
						std::to_string((data[offset + 1] & 0xF));
				}
				return std::to_string((data[offset + 1] >> 4) & 7) + ", " +
					std::to_string((data[offset + 1] & 0xF) * ((data[offset + 1] & 0x80) ? -1 : 1));
			},
			CommandAllow::Yes, CommandAllow::Warn, CommandAllow::Yes, CommandAllow::Warn,
			{
				{ 0xFF, 0xF9, 0xF9 },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeFmPan", "cPan",
			CommandType::FmPan, 2,
			CUBE_ARG_CONVERT {
				return ConvertFmPan(data[offset + 1], legacy);
			},
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::No, CommandAllow::Warn,
			{
				{ 0xFF, 0xFA, 0xFA },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeTempo", "cSetTempo",
			CommandType::Tempo, 2,
			CUBE_ARG_CONVERT {
				return std::to_string(data[offset + 1]);
			},
			CommandAllow::No, CommandAllow::No, CommandAllow::Yes, CommandAllow::No,
			{
				{ 0xFF, 0xFA, 0xFA },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeVibrato", "cVibrato",
			CommandType::Vibrato, 2,
			CUBE_ARG_CONVERT {
				return ConvertVibratoId((data[offset + 1] >> 4) & 0xF, legacy) + ", " +
					std::to_string(data[offset + 1] & 0xF);
			},
			CommandAllow::Yes, CommandAllow::Warn, CommandAllow::Yes, CommandAllow::Warn,
			{
				{ 0xFF, 0xFB, 0xFB },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeStaccato", "cRelease",
			CommandType::Staccato, 2,
			CUBE_ARG_CONVERT {
				return std::to_string(data[offset + 1]);
			},
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xFC, 0xFC },
				{ 0xFF, 0x00, 0x7F },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeLegato", "cSustain",
			CommandType::Legato, 2,
			nullptr,
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xFC, 0xFC },
				{ 0xFF, 0x80, 0x80 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeArticulate", "cArticulate",
			CommandType::Articulate, 2,
			CUBE_ARG_CONVERT {
				return std::to_string(data[offset + 1] & 0x7F);
			},
			CommandAllow::No, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xFC, 0xFC },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeFmSlide", "cSlide",
			CommandType::FmSlide, 2,
			CUBE_ARG_CONVERT {
				return std::to_string(data[offset + 1] & 0x7F);
			},
			CommandAllow::Yes, CommandAllow::No, CommandAllow::No, CommandAllow::No,
			{
				{ 0xFF, 0xFC, 0xFC },
				{ 0xFF, 0x81, 0xFE },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeFmSlideStop", "cSlideStop",
			CommandType::FmSlideStop, 2,
			nullptr,
			CommandAllow::Yes, CommandAllow::No, CommandAllow::No, CommandAllow::No,
			{
				{ 0xFF, 0xFC, 0xFC },
				{ 0xFF, 0xFF, 0xFF },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeFmVolume", "cVolFM",
			CommandType::FmVolume, 2,
			CUBE_ARG_CONVERT {
				return std::to_string(data[offset + 1]);
			},
			CommandAllow::Yes, CommandAllow::Warn, CommandAllow::No, CommandAllow::No,
			{
				{ 0xFF, 0xFD, 0xFD },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubePsgInstrument", "cInsVolPSG",
			CommandType::PsgInstrument, 2,
			CUBE_ARG_CONVERT {
				return ConvertPsgInstrumentId((data[offset + 1] >> 4) & 0xF, legacy) + ", " +
					std::to_string(data[offset + 1] & 0xF);
			},
			CommandAllow::No, CommandAllow::No, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xFD, 0xFD },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeFmInstrument", "cInsFM",
			CommandType::FmInstrument, 2,
			CUBE_ARG_CONVERT {
				return ConvertFmInstrumentId(data[offset + 1], legacy);
			},
			CommandAllow::Yes, CommandAllow::Warn, CommandAllow::Warn, CommandAllow::Warn,
			{
				{ 0xFF, 0xFE, 0xFE },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
		{
			"cubeStop", "cStop",
			CommandType::Stop, 3,
			nullptr,
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xFF, 0xFF },
				{ 0xFF, 0x00, 0x00 },
				{ 0xFF, 0x00, 0x00 }
			}
		},
		{
			"cubeOperation", "cPlay",
			CommandType::Operation, 3,
			CUBE_ARG_CONVERT {
				return std::to_string(data[offset + 1]);
			},
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xFF, 0xFF },
				{ 0x00, 0x00, 0x00 },
				{ 0xFF, 0x00, 0x00 }
			}
		},
		{
			"cubeJump", "cJump",
			CommandType::Jump, 3,
			CUBE_ARG_CONVERT {
				return GetLabel(data[offset + 1] | (data[offset + 2] << 8), true);
			},
			CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes, CommandAllow::Yes,
			{
				{ 0xFF, 0xFF, 0xFF },
				{ 0x00, 0x00, 0x00 },
				{ 0x00, 0x00, 0x00 }
			}
		},
	};

	// FM instrument arguments
	static FmArgumentInfo fm_args[] = {
		{
			"cubeFmMultiple", "cfiMultiple",
			0x00, 4, 0, 0x0F
		},
		{
			"cubeFmDetune", "cfiDetune",
			0x00, 4, 4, 0x0F
		},
		{
			"cubeFmTotalLevel", "cfiTotalLv",
			0x04, 4, 0, 0xFF
		},
		{
			"cubeFmAttackRate", "cfiAttack",
			0x08, 4, 0, 0x3F
		},
		{
			"cubeFmRateScale", "cfiRateScale",
			0x08, 4, 6, 0x03
		},
		{
			"cubeFmDecay1Rate", "cfiDecayRt1",
			0x0C, 4, 0, 0x7F
		},
		{
			"cubeFmAmEnable", "cfiAmpMod",
			0x0C, 4, 7, 0x01
		},
		{
			"cubeFmDecay2Rate", "cfiDecayRt2",
			0x10, 4, 0, 0xFF
		},
		{
			"cubeFmReleaseRate", "cfiReleaseRt",
			0x14, 4, 0, 0x0F
		},
		{
			"cubeFmDecayLevel", "cfiDecayLv",
			0x14, 4, 4, 0x0F
		},
		{
			"cubeFmSsgEg", "cfiSSGEG",
			0x18, 4, 0, 0xFF
		},
		{
			"cubeFmAlgorithm", "cfiAlgorithm",
			0x1C, 1, 0, 0x07
		},
		{
			"cubeFmFeedback", "cfiFeedback",
			0x1C, 1, 3, 0x1F
		}
	};

	// Labels
	static std::unordered_map<int, std::string>* labels{ nullptr };

	/*
	 * Get channel type from channel ID
	 * 
	 * ARGUMENTS:
	 *     channel_id - Channel ID
	 *     use_fm6    - Use FM6 instead of DAC
	 * RETURNS:
	 *     Channel type
	 */
	ChannelType GetChannelType(const int channel_id, const bool use_fm6)
	{
		if (channel_id >= CUBE_CHANNEL_FM1 && channel_id <= CUBE_CHANNEL_FM5) {
			return ChannelType::Fm;
		} else if (channel_id == CUBE_CHANNEL_FM6) {
			return use_fm6 ? ChannelType::Fm : ChannelType::Dac;
		} else if (channel_id >= CUBE_CHANNEL_PSG1 && channel_id <= CUBE_CHANNEL_PSG3) {
			return ChannelType::Psg;
		} else if (channel_id == CUBE_CHANNEL_NOISE) {
			return ChannelType::Noise;
		}
		return ChannelType::Invalid;
	}

	/*
	 * Read file
	 * 
	 * ARGUMENTS:
	 *     filename  - Filename
	 *     data      - Data buffer
	 *     max_size  - Max buffer size
	 * RETURNS:
	 *     Data buffer size
	 */
	static int ReadFile(const std::string& filename, unsigned char*& data, const std::streampos max_size)
	{
		std::ifstream file(filename, std::ios::binary);
		if (!file.is_open()) {
			throw std::runtime_error("Failed to open file for reading.");
		}

		file.seekg(0, file.end);
		std::streampos file_size = file.tellg();
		if (file_size > max_size) {
			file_size = max_size;
			std::cout << "Warning: File is too large, so it will be truncated.\n";
		} else if (file_size == 0) {
			file.close();
			throw std::runtime_error("File is empty.");
		}
		file.seekg(0, file.beg);

		int data_size = static_cast<int>(file_size);
		data = new unsigned char[data_size];
		file.read(reinterpret_cast<char*>(data), data_size);
		int read = static_cast<int>(file.gcount());
		file.close();

		if (read != data_size) {
			throw std::runtime_error("Failed to read data from file.");
		}
		return static_cast<int>(data_size);
	}

	/*
	 * Read sound file
	 * 
	 * ARGUMENTS:
	 *     filename    - Filename
	 *     data        - Data buffer
	 *     base_offset - Base offset
	 * RETURNS:
	 *     Data buffer size
	 */
	int ReadSoundFile(const std::string& filename, unsigned char*& data, const int base_offset)
	{
		return ReadFile(filename, data, ((base_offset >= 0x8000) ? 0x8000 : 0x2000) - (base_offset & 0x7FFF));
	}

	/*
	 * Read FM instruments file
	 *
	 * ARGUMENTS:
	 *     filename - Filename
	 *     data     - Data buffer
	 * RETURNS:
	 *     Data buffer size
	 */
	int ReadFmInstrumentsFile(const std::string& filename, unsigned char*& data)
	{
		return ReadFile(filename, data, FM_INSTRUMENT_SIZE * 256);
	}
	
	/*
	 * Parse command type
	 * 
	 * ARGUMENTS:
	 *     data        - Data buffer
	 *     parse       - Parse buffer
	 *     size        - Buffer size
	 *     offset      - Buffer offset
	 *     base_offset - Base offset
	 *     channel     - Channel type
	 *     prefix      - Label prefix
	 *     legacy      - Legacy naming mode
	 * RETURNS:
	 *     Command type
	 */
	CommandType ParseCommandType(const unsigned char* data, CommandType* parse, const int size, int& offset,
		const int base_offset, const ChannelType channel, const std::string& prefix, const bool legacy)
	{
		std::string channel_string = "";
		switch (channel) {
			case ChannelType::Fm:
				channel_string = "FM";
				break;

			case ChannelType::Dac:
				channel_string = "DAC";
				break;

			case ChannelType::Psg:
				channel_string = "PSG";
				break;

			case ChannelType::Noise:
				channel_string = "noise";
				break;

			case ChannelType::Invalid:
				throw std::runtime_error("Invalid channel type detected while getting channel string.");
		}

		for (int i = 0; i < sizeof(commands) / sizeof(CommandInfo); i++) {
			CommandAllow can_check = CommandAllow::No;
			switch (channel) {
				case ChannelType::Fm:
					can_check = commands[i].fm;
					break;

				case ChannelType::Dac:
					can_check = commands[i].dac;
					break;

				case ChannelType::Psg:
					can_check = commands[i].psg;
					break;

				case ChannelType::Noise:
					can_check = commands[i].noise;
					break;

				case ChannelType::Invalid:
					throw std::runtime_error("Invalid channel type detected while parsing command type.");
			}

			if (can_check != CommandAllow::No) {
				bool found = true;
				for (int j = 0; j < MAX_COMMAND_SIZE; j++) {
					if (commands[i].pattern[j].mask != 0) {
						if (j > 0 && (offset + j) >= size) {
							throw std::runtime_error("Reached end of file prematurely.");
						}
						int value = data[offset + j] & commands[i].pattern[j].mask;
						if (value < commands[i].pattern[j].min || value > commands[i].pattern[j].max) {
							found = false;
							break;
						}
					}
				}

				if (found) {
					if (can_check == CommandAllow::Warn) {
						std::cout << "Warning: " << (!legacy ? commands[i].name : commands[i].legacy_name) << " command found in " <<
							channel_string << " channel data at offset 0x" << GetHex(offset, 4) << ".\n";
					}
					parse[offset] = commands[i].type;
					for (int j = 1; j < commands[i].size; j++) {
						parse[offset + j] = CommandType::Argument;
					}
					if (commands[i].type == CommandType::Jump) {
						offset = data[offset + 1] | (data[offset + 2] << 8);
						AddLabel(offset, prefix + "Jump" + GetHex(offset, 4));
						offset -= base_offset;
					} else {
						offset += commands[i].size;
					}
					return commands[i].type;
				}
			}
		}

		throw std::runtime_error("Unsupported command found at offset 0x" + GetHex(offset, 4) + ".");
	}

	/*
	 * Get command name with tabs
	 * 
	 * ARGUMENTS:
	 *     name   - Command name
	 *     legacy - Legacy naming mode
	 * RETURNS:
	 *     Command name with tabs
	 */
	static std::string GetTabbedCommandName(const std::string& name, const bool legacy)
	{
		std::string convert = "\t" + name;
		for (int j = 0; j < std::max(1, static_cast<int>(std::ceil(((!legacy ? 24 : 16) - name.length()) / 8.0f))); j++) {
			convert += '\t';
		}
		return convert;
	}

	/*
	 * Convert header sound type
	 *
	 * ARGUMENTS:
	 *     sound  - Sound type
	 *     legacy - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertHeaderType(const SoundType sound, const bool legacy)
	{
		std::string convert = GetTabbedCommandName(!legacy ? "cubeType" : "cType", legacy);
		switch (sound) {
			case SoundType::Music:
				convert += !legacy ? "CUBE_SOUND_MUSIC" : "ctMusic";
				break;

			case SoundType::Sfx1:
				convert += !legacy ? "CUBE_SOUND_SFX_1" : "ctSFX1";
				break;

			case SoundType::Sfx2:
				convert += !legacy ? "CUBE_SOUND_SFX_2" : "ctSFX2";
				break;

			case SoundType::Invalid:
				throw std::runtime_error("Invalid sound type detected while converting header type.");
		}
		return convert;
	}

	/*
	 * Convert header parameter
	 *
	 * ARGUMENTS:
	 *     param  - Parameter value
	 *     driver - Driver type
	 *     legacy - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertHeaderParam(const int param, const DriverType driver, const bool legacy)
	{
		switch (driver) {
			case DriverType::MeanBean:
				return GetTabbedCommandName(!legacy ? "cubeMusicFadeOut" : "cFadeOut", legacy) + std::to_string(param);

			case DriverType::ShiningForce2:
				return GetTabbedCommandName(!legacy ? "cubeMusicUseFm6" : "cUseFM6", legacy) + std::to_string(param);

			case DriverType::Invalid:
				throw std::runtime_error("Invalid driver type detected while converting header parameter.");
		}

		throw std::runtime_error("Failed to convert header parameter.");
	}

	/*
	 * Convert header tempo
	 *
	 * ARGUMENTS:
	 *     tempo  - Tempo
	 *     legacy - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertHeaderTempo(const int tempo, const bool legacy)
	{
		return GetTabbedCommandName(!legacy ? "cubeMusicTempo" : "cTempo", legacy) + std::to_string(tempo);
	}

	/*
	 * Convert header channel address
	 *
	 * ARGUMENTS:
	 *     address - Channel address
	 *     legacy  - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertHeaderChannel(const int address, const bool legacy)
	{
		return GetTabbedCommandName(!legacy ? "cubeChannel" : "cChannel", legacy) + GetLabel(address, true);
	}

	/*
	 * Convert note
	 * 
	 * ARGUMENTS:
	 *     note    - Note ID
	 *     channel - Channel type
	 *     legacy  - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertNote(const int note, const ChannelType channel, const bool legacy)
	{
		static const char* note_labels[][2] = {
			{ "CUBE_NOTE_C",  "cnC" },
			{ "CUBE_NOTE_CS", "cnCs" },
			{ "CUBE_NOTE_D",  "cnD" },
			{ "CUBE_NOTE_DS", "cnDs" },
			{ "CUBE_NOTE_E",  "cnE" },
			{ "CUBE_NOTE_F",  "cnF" },
			{ "CUBE_NOTE_FS", "cnFs" },
			{ "CUBE_NOTE_G",  "cnG" },
			{ "CUBE_NOTE_GS", "cnGs" },
			{ "CUBE_NOTE_A",  "cnA" },
			{ "CUBE_NOTE_AS", "cnAs" },
			{ "CUBE_NOTE_B",  "cnB" }
		};

		static const char* noise_labels[][2] = {
			{ "CUBE_PERIODIC_2",   "cnPeriodic2" },
			{ "CUBE_PERIODIC_4",   "cnPeriodic4" },
			{ "CUBE_PERIODIC_8",   "cnPeriodic8" },
			{ "CUBE_PERIODIC_CH3", "cnPeriodicCh3" },
			{ "CUBE_WHITE_2",      "cnWhite2" },
			{ "CUBE_WHITE_4",      "cnWhite4" },
			{ "CUBE_WHITE_8",      "cnWhite8" },
			{ "CUBE_WHITE_CH3",    "cnWhiteCh3" }
		};

		if (note == 0x70) {
			return !legacy ? "CUBE_NOTE_REST" : "cnRst";
		}

		switch (channel) {
			case ChannelType::Fm:
			case ChannelType::Psg:
				return note_labels[note % 12][!legacy ? 0 : 1] + std::to_string(note / 12);

			case ChannelType::Dac:
				return (!legacy ? "CUBE_DAC_" : "cdId") + std::to_string(note);

			case ChannelType::Noise:
				if (note < 8) {
					return noise_labels[note][!legacy ? 0 : 1];
				}
				return note_labels[note % 12][!legacy ? 0 : 1] + std::to_string(note / 12);

			case ChannelType::Invalid:
				throw std::runtime_error("Invalid channel type detected while converting note.");
		}
		return std::to_string(note);
	}

	/*
	 * Convert FM pan setting
	 * 
	 * ARGUMENTS:
	 *     pan    - FM pan setting
	 *     legacy - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertFmPan(const int pan, const bool legacy)
	{
		switch (pan) {
			case 0x00:
				return !legacy ? "CUBE_PAN_NONE" : "cpNone";

			case 0x40:
				return !legacy ? "CUBE_PAN_RIGHT" : "cpRight";

			case 0x80:
				return !legacy ? "CUBE_PAN_LEFT" : "cpLeft";

			case 0xC0:
				return !legacy ? "CUBE_PAN_CENTER" : "cpCenter";
		}
		return std::to_string(pan);
	}

	/*
	 * Convert vibrato ID
	 *
	 * ARGUMENTS:
	 *     vibrato - Vibrato ID
	 *     legacy  - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertVibratoId(const int vibrato, const bool legacy)
	{
		return (!legacy ? "CUBE_VIBRATO_" : "cvId") + std::to_string(vibrato);
	}

	/*
	 * Convert PSG instrument ID
	 *
	 * ARGUMENTS:
	 *     instrument - PSG instrument ID
	 *     legacy     - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertPsgInstrumentId(const int instrument, const bool legacy)
	{
		return (!legacy ? "CUBE_PSG_" : "cpiId") + std::to_string(instrument);
	}

	/*
	 * Convert FM instrument ID
	 *
	 * ARGUMENTS:
	 *     instrument - FM instrument ID
	 *     legacy     - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertFmInstrumentId(const int instrument, const bool legacy)
	{
		return (!legacy ? "CUBE_FM_" : "cfiId") + std::to_string(instrument);
	}

	/*
	 * Convert command
	 *
	 * ARGUMENTS:
	 *     data        - Data buffer
	 *     parse       - Parse buffer
	 *     size        - Buffer size
	 *     offset      - Buffer offset
	 *     base_offset - Base offset
	 *     legacy      - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertCommand(const unsigned char* data, CommandType* parse, const int size, const int offset,
		const int base_offset, const bool legacy)
	{
		if (parse[offset] == CommandType::Unused) {
			return GetTabbedCommandName(!legacy ? "cubeByte" : "cByte", legacy) + std::to_string(data[offset]);
		} else if (parse[offset] != CommandType::Argument) {
			for (int i = 0; i < sizeof(commands) / sizeof(CommandInfo); i++) {
				if (parse[offset] == commands[i].type) {
					std::string name = !legacy ? (std::string)commands[i].name : (std::string)commands[i].legacy_name;
					if (commands[i].convert == nullptr) {
						return '\t' + name;
					}
					std::string convert = GetTabbedCommandName(name, legacy);
					if ((offset + commands[i].size) > size) {
						throw std::runtime_error("Reached end of file prematurely.");
					}
					return convert + commands[i].convert(data, parse, size, offset, base_offset, legacy);
				}
			}
		}
		return "";
	}

	/*
	 * Get FM instrument start macro
	 * 
	 * ARGUMENTS:
	 *     legacy - Legacy naming mode
	 * RETURNS:
	 *     Macro string
	 */
	std::string GetFmInstrumentsStart(const bool legacy)
	{
		return (std::string)"\t" + (!legacy ? "cubeFmStart" : "cfiStart");
	}

	/*
	 * Convert FM instrument
	 *
	 * ARGUMENTS:
	 *     data   - Data buffer
	 *     size   - Buffer size
	 *     offset - Buffer offset
	 *     id     - FM instrument ID
	 *     legacy - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertFmInstrument(const unsigned char* data, const int size, const int offset,
		const int id, const bool legacy)
	{
		if ((offset + FM_INSTRUMENT_SIZE) > size) {
			throw std::runtime_error("Reached end of file prematurely.");
		}

		std::string convert = "\t; FM instrument " + std::to_string(id) + '\n';
		for (int i = 0; i < FM_INSTRUMENT_SIZE; i++) {
			if ((i % 12) == 0) {
				convert += "\t; ";
			}
			convert += GetHex(data[offset + i], 2);
			if ((i % 12) == 11 || i == (FM_INSTRUMENT_SIZE - 1)) {
				convert += '\n';
			} else if ((i % 4) == 3) {
				convert += "   ";
			} else {
				convert += ' ';
			}
		}

		for (int i = 0; i < sizeof(fm_args) / sizeof(FmArgumentInfo); i++) {
			convert += GetTabbedCommandName(!legacy ? fm_args[i].name : fm_args[i].legacy_name, legacy);
			for (int j = 0; j < fm_args[i].count; j++) {
				convert += std::to_string((data[offset + fm_args[i].offset + j] >> fm_args[i].shift) & fm_args[i].mask);
				if (j < (fm_args[i].count - 1)) {
					convert += ", ";
				}
			}
			convert += '\n';
		}

		return convert;
	}

	/*
	 * Create labels
	 */
	void CreateLabels()
	{
		if (labels == nullptr) {
			labels = new std::unordered_map<int, std::string>();
		}
	}
	
	/*
	 * Add label
	 * 
	 * ARGUMENTS:
	 *     offset - Offset of label
	 *     label  - Label to add
	 */
	void AddLabel(const int offset, const std::string& label)
	{
		if (labels->find(offset) == labels->end()) {
			(*labels)[offset] = label;
		}
	}

	/*
	 * Get label
	 * 
	 * ARGUMENTS:
	 *     offset - Offset of label
	 *     raw    - Return raw value if label not found
	 * RETURNS:
	 *     Label at offset
	 */
	std::string GetLabel(const int offset, const bool raw)
	{
		if (labels->find(offset) == labels->end()) {
			return raw ? std::to_string(offset) : "";
		}
		return (*labels)[offset];
	}

	/*
	 * Delete labels
	 */
	void DeleteLabels()
	{
		if (labels != nullptr) {
			delete labels;
			labels = nullptr;
		}
	}
}