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

int main(int argc, char* argv[])
{
	try {
		if (argc < 2) {
			std::cout << "cube2asm (-f) (-l) -d [driver] -p [prefix] (-b [offset]) (-h [offset]) (-u) -o [output] [input]\n" <<
			             "    -f          - Convert FM instruments\n" <<
			             "    -l          - Legacy naming mode\n" <<
			             "    -d [driver] - Driver type (Required for sound conversion)\n" <<
			             "                  0 = Dr. Robotnik's Mean Bean Machine\n" <<
			             "                  1 = Shining Force II\n" <<
			             "    -p [prefix] - Label prefix (Required for sound conversion)\n" <<
			             "    -b [offset] - Sound Z80 base offset (Default: 0)\n" <<
			             "    -h [offset] - Sound header offset (Default: 0)\n" <<
			             "    -u          - Use FM6 for SFX type 1 conversion\n" <<
			             "    -o [output] - Output filename\n" <<
			             "    [input]     - Input filename\n";
			return 0;
		}

		std::string in_filename = "";
		std::string out_filename = "";
		bool convert_fm = false;

		Cube2Asm::DriverType driver = Cube2Asm::DriverType::Invalid;
		int base_offset = 0;
		int header_offset = 0;
		bool sfx1_use_fm6 = false;
		bool legacy = false;
		std::string prefix = "";

		for (int i = 1; i < argc; i++) {
			if (strlen(argv[i]) == 2 && argv[i][0] == '-') {
				switch (argv[i][1]) {
					case 'b':
						if (i++ >= (argc - 1)) {
							throw std::runtime_error("Missing base offset value.");
						}
						try {
							base_offset = std::stoi(argv[i], nullptr, 0);
							if (base_offset < 0 || base_offset >= 0x10000) {
								throw std::runtime_error("Invalid base offset.");
							}
						} catch (std::exception& e) {
							throw std::runtime_error("Invalid base offset.");
						}
						break;

					case 'd':
						if (i++ >= (argc - 1)) {
							throw std::runtime_error("Missing driver type value.");
						}
						try {
							switch (std::stoi(argv[i], nullptr, 0)) {
								case 0:
									driver = Cube2Asm::DriverType::MeanBean;
									break;

								case 1:
									driver = Cube2Asm::DriverType::ShiningForce2;
									break;

								default:
									throw std::runtime_error("Invalid driver type.");
							}
						} catch (std::exception& e) {
							throw std::runtime_error("Invalid driver type.");
						}
						break;

					case 'f':
						convert_fm = true;
						break;

					case 'h':
						if (i++ >= (argc - 1)) {
							throw std::runtime_error("Missing header offset value.");
						}
						try {
							header_offset = std::stoi(argv[i], nullptr, 0);
							if (header_offset < 0 || header_offset >= 0x10000) {
								throw std::runtime_error("Invalid header offset.");
							}
						} catch (std::exception& e) {
							throw std::runtime_error("Invalid header offset.");
						}
						break;

					case 'l':
						legacy = true;
						break;

					case 'o':
						if (i++ >= (argc - 1)) {
							throw std::runtime_error("Missing output filename.");
						}
						if (out_filename.length() != 0) {
							throw std::runtime_error("Output filename already defined.");
						}
						out_filename = argv[i];
						break;

					case 'p':
						if (i++ >= (argc - 1)) {
							throw std::runtime_error("Missing label prefix.");
						}
						if (prefix.length() != 0) {
							throw std::runtime_error("Label prefix already defined.");
						}
						prefix = argv[i];
						break;

					case 'u':
						sfx1_use_fm6 = true;
						break;
				}
			} else {
				if (in_filename.length() != 0) {
					throw std::runtime_error("Input filename already defined.");
				}
				in_filename = argv[i];
			}
		}

		if (in_filename.length() == 0) {
			throw std::runtime_error("Input filename not defined.");
		} else if (out_filename.length() == 0) {
			throw std::runtime_error("Output filename not defined.");
		}

		if (!convert_fm) {
			if (driver == Cube2Asm::DriverType::Invalid) {
				throw std::runtime_error("Driver type not defined.");
			} else if (prefix.length() == 0) {
				throw std::runtime_error("Label prefix not defined.");
			}
			
			std::unique_ptr<Cube2Asm::Sound> sound = std::make_unique<Cube2Asm::Sound>(in_filename, driver, base_offset, header_offset, sfx1_use_fm6, legacy);
			sound->Convert(out_filename, prefix);
		} else {
			std::unique_ptr<Cube2Asm::FmInstruments> fm_instruments = std::make_unique<Cube2Asm::FmInstruments>(in_filename, legacy);
			fm_instruments->Convert(out_filename);
		}
	} catch (std::exception& e) {
		std::cout << "Error: " << e.what() << '\n';
		return -1;
	}

	return 0;
}