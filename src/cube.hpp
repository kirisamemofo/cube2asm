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

#ifndef CUBE2ASM_CUBE_HPP
#define CUBE2ASM_CUBE_HPP

namespace Cube2Asm
{
	// Maximum size of command
	constexpr int MAX_COMMAND_SIZE = 3;

	// Size of FM instrument
	constexpr int FM_INSTRUMENT_SIZE = 0x1D;

	// Driver type
	enum class DriverType
	{
		Invalid = 0,
		MeanBean,
		ShiningForce2
	};

	// Sound type
	enum class SoundType
	{
		Invalid = 0,
		Music,
		Sfx1,
		Sfx2
	};

	// Channel type
	enum class ChannelType
	{
		Invalid = 0,
		Fm,
		Dac,
		Psg,
		Noise
	};

	// Channel ID
	enum
	{
		CUBE_CHANNEL_FM1 = 0,
		CUBE_CHANNEL_FM2,
		CUBE_CHANNEL_FM3,
		CUBE_CHANNEL_FM4,
		CUBE_CHANNEL_FM5,
		CUBE_CHANNEL_FM6,
		CUBE_CHANNEL_PSG1,
		CUBE_CHANNEL_PSG2,
		CUBE_CHANNEL_PSG3,
		CUBE_CHANNEL_NOISE,
		CUBE_CHANNEL_COUNT,
		CUBE_CHANNEL_DAC = CUBE_CHANNEL_COUNT
	};
	
	// Command type
	enum class CommandType
	{
		Unused = 0,
		Argument,
		FmNote,
		DacNote,
		PsgNote,
		NoiseNote,
		FmNoteLength,
		DacNoteLength,
		PsgNoteLength,
		NoiseNoteLength,
		LoopStart,
		VoltaStart,
		Volta1,
		Volta2,
		Volta3,
		VoltaEnd,
		LoopEnd,
		RepeatStart,
		RepeatEnd,
		NoteShift,
		FmPan,
		Tempo,
		Vibrato,
		Staccato,
		Legato,
		Articulate,
		FmSlide,
		FmSlideStop,
		FmVolume,
		PsgInstrument,
		FmInstrument,
		Stop,
		Operation,
		Jump
	};

	/*
	 * Command argument converter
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
	typedef std::string(*ArgumentConvert)(const unsigned char* data, CommandType* parse, const int size, const int offset,
		const int base_offset, const bool legacy);

	// Command allow flags
	enum class CommandAllow
	{
		Yes = 0,
		No,
		Warn
	};

	// Command info
	struct CommandInfo
	{
		const char* name;
		const char* legacy_name;
		CommandType type;
		int size;
		ArgumentConvert convert;
		CommandAllow fm;
		CommandAllow dac;
		CommandAllow psg;
		CommandAllow noise;
		struct
		{
			int mask;
			int min;
			int max;
		} pattern[MAX_COMMAND_SIZE];
	};

	// FM instrument argument info
	struct FmArgumentInfo
	{
		const char* name;
		const char* legacy_name;
		int offset;
		int count;
		int shift;
		int mask;
	};

	/*
	 * Get channel type from channel ID
	 * 
	 * ARGUMENTS:
	 *     channel_id - Channel ID
	 *     use_fm6    - Use FM6 instead of DAC
	 * RETURNS:
	 *     Channel type
	 */
	ChannelType GetChannelType(const int channel_id, const bool use_fm6);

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
	int ReadSoundFile(const std::string& filename, unsigned char*& data, const int base_offset);

	/*
	 * Read FM instruments file
	 *
	 * ARGUMENTS:
	 *     filename - Filename
	 *     data     - Data buffer
	 * RETURNS:
	 *     Data buffer size
	 */
	int ReadFmInstrumentsFile(const std::string& filename, unsigned char*& data);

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
		const int base_offset, const ChannelType channel, const std::string& prefix, const bool legacy);

	/*
	 * Convert byte
	 *
	 * ARGUMENTS:
	 *     value  - Byte value
	 *     legacy - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertByte(const int value, const bool legacy);

	/*
	 * Convert header sound type
	 *
	 * ARGUMENTS:
	 *     sound  - Sound type
	 *     legacy - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertHeaderType(const SoundType sound, const bool legacy);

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
	std::string ConvertHeaderParam(const int param, const DriverType driver, const bool legacy);

	/*
	 * Convert header tempo
	 *
	 * ARGUMENTS:
	 *     tempo  - Tempo
	 *     legacy - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertHeaderTempo(const int tempo, const bool legacy);

	/*
	 * Convert header channel address
	 *
	 * ARGUMENTS:
	 *     address - Channel address
	 *     legacy  - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertHeaderChannel(const int address, const bool legacy);

	/*
	 * Convert note
	 * 
	 * ARGUMENTS:
	 *     note         - Note ID
	 *     channel_type - Channel type
	 *     legacy       - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertNote(const int note, const ChannelType channel, const bool legacy);

	/*
	 * Convert FM pan setting
	 *
	 * ARGUMENTS:
	 *     pan    - FM pan setting
	 *     legacy - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertFmPan(const int pan, const bool legacy);

	/*
	 * Convert vibrato ID
	 *
	 * ARGUMENTS:
	 *     vibrato - Vibrato ID
	 *     legacy  - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertVibratoId(const int vibrato, const bool legacy);

	/*
	 * Convert PSG instrument ID
	 *
	 * ARGUMENTS:
	 *     instrument - PSG instrument ID
	 *     legacy     - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertPsgInstrumentId(const int instrument, const bool legacy);

	/*
	 * Convert FM instrument ID
	 *
	 * ARGUMENTS:
	 *     instrument - FM instrument ID
	 *     legacy     - Legacy naming mode
	 * RETURNS:
	 *     Converted string
	 */
	std::string ConvertFmInstrumentId(const int instrument, const bool legacy);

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
		const int base_offset, const bool legacy);

	/*
	 * Get FM instrument start macro
	 *
	 * ARGUMENTS:
	 *     legacy - Legacy naming mode
	 * RETURNS:
	 *     Macro string
	 */
	std::string GetFmInstrumentsStart(const bool legacy);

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
		const int id, const bool legacy);

	/*
	 * Create labels
	 */
	void CreateLabels();

	/*
	 * Add label
	 *
	 * ARGUMENTS:
	 *     offset - Offset of label
	 *     label  - Label to add
	 */
	void AddLabel(const int offset, const std::string& label);

	/*
	 * Get label
	 *
	 * ARGUMENTS:
	 *     offset - Offset of label
	 *     raw    - Return raw value if label not found
	 * RETURNS:
	 *     Label at offset
	 */
	std::string GetLabel(const int offset, const bool raw);

	/*
	 * Delete labels
	 */
	void DeleteLabels();
}

#endif // CUBE2ASM_CUBE_HPP