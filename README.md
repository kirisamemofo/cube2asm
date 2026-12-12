# cube2asm
[![Build Status](https://github.com/devon-artmeier/cube2asm/actions/workflows/cmake-multi-platform.yml/badge.svg)](https://github.com/devon-artmeier/cube2asm/actions/workflows/cmake-multi-platform.yml)

This is a converter for data for the Cube sound driver, including macro files (only ASM68K and AS Macro Assembler are supported at this moment). The Mean Bean Machine and Shining Force II variants of the driver are supported. The macro files can be configured to set the driver type and whether to use legacy names (used during prototyping and Mean Bean Machine researching).

Special thanks to Wiz (wizardwhosaysni) from Shining Force Central for their documentation of the Cube sound driver. The resources I used can be found [here](https://github.com/wizardwhosaysni/SF2DISASM/tree/master/disasm/code/common/tech/sound) and [here](https://github.com/wizardwhosaysni/CUBEWIZ). Also thanks to DaxKatter for testing.

## Usage

    cube2asm (-f) (-l) -d [driver] -p [prefix] (-b [offset]) (-h [offset]) (-u) -o [output] [input]
        -f          - Convert FM instruments
        -l          - Legacy naming mode
        -d [driver] - Driver type (Required for sound conversion)
                      0 = Dr. Robotnik's Mean Bean Machine
                      1 = Shining Force II
        -p [prefix] - Label prefix (Required for sound conversion)
        -b [offset] - Sound Z80 base offset (Default: 0)
        -h [offset] - Sound header offset (Default: 0)
        -u          - Use FM6 for SFX type 1 conversion
        -o [output] - Output filename
        [input]     - Input filename

## Build Instructions

CMake is required to build this.

* On Windows, you can run "make.bat" and the built executable will be put in the "out/bin" folder.
* On other systems, you can call "make" and then "make install".
