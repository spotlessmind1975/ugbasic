#ifndef __UGBASICSYMBOLS__
#define __UGBASICSYMBOLS__

/*****************************************************************************
 * ugBASIC - an isomorphic BASIC language compiler for retrocomputers        *
 *****************************************************************************
 * Copyright 2021-2026 Marco Spedaletti (asimov@mclink.it)
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *----------------------------------------------------------------------------
 * Concesso in licenza secondo i termini della Licenza Apache, versione 2.0
 * (la "Licenza"); è proibito usare questo file se non in conformità alla
 * Licenza. Una copia della Licenza è disponibile all'indirizzo:
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Se non richiesto dalla legislazione vigente o concordato per iscritto,
 * il software distribuito nei termini della Licenza è distribuito
 * "COSÌ COM'È", SENZA GARANZIE O CONDIZIONI DI ALCUN TIPO, esplicite o
 * implicite. Consultare la Licenza per il testo specifico che regola le
 * autorizzazioni e le limitazioni previste dalla medesima.
 ****************************************************************************/

/**
 * @brief Type of dialects
 *
 * Select the language variant of ugBASIC that governs the semantics of 
 * keywords and syntactic constructs. This determines the active dialect 
 * for ugBASIC, controlling the semantic behavior of keywords and the rules 
 * for syntax parsing.
 */

typedef enum _Dialect {

    /** 
     *  ugBASIC language (default) (<b>UGBASIC</b>)
     */
    DI_UGBASIC = 0,

    /** 
     *  Tuned Simons' BASIC  (<b>TSB</b>)
     */
    DI_TSB = 1,

    /** 
     *  Atari (8 bit) BASIC (<b>ATARI</b>, <b>ATARI BASIC</b>)
     */
    DI_ATARI_BASIC = 2,

    /** 
     *  Extended Color BASIC (<b>EXTENDED COLOR BASIC</b>)
     */
    DI_ECB = 3,

    /** 
     *  Thomson BASIC (<b>THOMSON BASIC</b>)
     */
    DI_THOMSON = 4

} Dialect;

/**
 * @brief Type of television video standards
 *
 * An enumeration that identifies the television video standard and hardware timing upon which a program 
 * in ugBASIC is executed or configured. It allows for the distinction between PAL systems (typically 50 Hz / 625 lines) 
 * and NTSC systems (typically ~60 Hz / 525 lines), which is useful for adjusting synchronization, game pacing, 
 * animation timing, and compatibility across the various target platforms supported by the compiler.
 */

typedef enum _VideoOutputStandard {

    /**
     * Automatic detection or not interested  (<b>NONE</b> or <b>AUTO</b>)
     */
    VOS_NONE = 0,

    /**
     * PAL systems (<b>PAL</b>)
     */
    VOS_PAL = 1,

    /**
     * NTSC systems (<b>NTSC</b>)
     */
    VOS_NTSC = 2

} VideoOutputStandard;

/**
 * @brief Type of compression
 *
 * Enumeration dedicated to compression methods defines the various algorithms available 
 * for reducing the size of data—such as graphical resources, audio, or memory blocks—and 
 * managing its decompression on the target system. This enumeration is used within directives 
 * or functions that select the compression format for assets, or for packing/unpacking 
 * operations within a program. It allows for balancing storage space, decompression speed, 
 * and the footprint of the runtime/decompression code, based on the specific resources of the 
 * target hardware.
 */
typedef enum _Compression {

    /**
    * No compression algorithm is applied. Data is kept in its raw, uncompressed format, 
    * prioritizing immediate access speed and avoiding decompression overhead, at the cost 
    * of higher memory usage.
    */
    CMP_NONE = 0,

    /**
     * <b>MSC1</b> - A block-based (4-byte) lossless compression algorithm featuring a dynamic dictionary; 
     * it is designed to achieve a good compression ratio while maintaining efficient 
     * decompression on 8-bit architectures.
     */
    CMP_MSC1 = 1,

    /**
    * <b>RLE</b> - ompression based on repeated sequences of identical symbols. It is highly 
    * lightweight in terms of both decompression code and working memory, making it effective 
    * for data containing long repetitions (such as bitmaps, backgrounds, or uniform areas), 
    * though less suitable for highly variable or random data.
    */
    CMP_RLE = 2

} Compression;

/**
 * @brief Type of music tracks
 *
 * The enumeration type identifies the music formats supported by ugBASIC for loading 
 * and playing audio tracks.
 */
typedef enum _MusicType {

    /**
     * Automatic detection of the music format based on the resource's content or 
     * file extension.
     */
    MUSIC_TYPE_AUTO = 0,

    /**
     * Isomorphic Audio Format
     */
    MUSIC_TYPE_IAF = 1,

    /**
     * Standard MIDI music format
     */
    MUSIC_TYPE_MID = 2,

    /**
     * Programmable Sound Generator format
     */
    MUSIC_TYPE_PSG = 4,

    /**
     * SJ2 - 2 voice squarewave
     */
    MUSIC_TYPE_SJ2 = 5

} MusicType;

/**
 * @brief Type of format for file storage
 *
 * This enumeration defines the supported import formats for when a file is 
 * added to or converted for use within mass storage in ugBASIC. It allows 
 * the compiler to distinguish between direct acquisition—without any 
 * transformations—and structured conversion from tabular data.
 */
typedef enum _FileStorageFormat {

    /**
     * The source file is copied or packaged into mass storage "as is," 
     * preserving the exact original sequence of bytes without any 
     * processing or decoding.
     */
    FSF_BINARY = 0,

    /**
     * The source file is interpreted as tabular, delimiter-separated text (CSV) 
     * and translated into the data representation expected by the runtime or the 
     * target structure within ugBASIC.
     */
    FSF_CSV = 1

} FileStorageFormat;

/**
 * @brief Type of binary output file for executables
 *
 * This enumeration lists the binary and image/container formats 
 * that ugBASIC can generate from source code and its associated 
 * resources; this encompasses everything from raw or headered binary 
 * streams to native formats for home computers, consoles, tape drives, 
 * floppy disks, cartridges, and expansion hardware.
 */

typedef enum _OutputFileType {

    /**
     * Raw binary format ("as is") or with a header
     */
    OUTPUT_FILE_TYPE_BIN = 0,

    /**
     * Commodore PRG format (with a 2-byte load address)
     */
    OUTPUT_FILE_TYPE_PRG = 1,

    /**
     * XEX executable/loadable format for 8-bit Atari systems
     */
    OUTPUT_FILE_TYPE_XEX = 2,

    /**
     * K7 cassette format for Thomson and Olivetti Prodest
     * (original format based on Dino Florenzi's code)
     */
    OUTPUT_FILE_TYPE_K7_ORIGINAL = 3,

    /**
     * K7 cassette format for Thomson and Olivetti Prodest (current)
     */
    OUTPUT_FILE_TYPE_K7_NEW = 4,

    /**
     * TAP tape image format for ZX Spectrum
     */
    OUTPUT_FILE_TYPE_TAP = 5,

    /**
     * CAS cassette format
     */
    OUTPUT_FILE_TYPE_CAS = 6,

    /**
     * ROM image for consoles or MSX computers
     */
    OUTPUT_FILE_TYPE_ROM = 7,

    /**
     * D64 disk image for Commodore 1541 floppy drives
     */
    OUTPUT_FILE_TYPE_D64 = 8,

    /**
     * DSK disk image (e.g., for Amstrad CPC 664 and Coco 1/2/3)
     */
    OUTPUT_FILE_TYPE_DSK = 9,

    /**
     * ATR disk image for 8-bit Atari systems
     */
    OUTPUT_FILE_TYPE_ATR = 10,

    /**
     * REU (RAM Expansion Unit) image for Commodore 64
     */
    OUTPUT_FILE_TYPE_REU = 11,

    /**
     * RAM format for TRS-80 Color Computer / for use with emulators
     */
    OUTPUT_FILE_TYPE_RAM = 12,

    /**
     * GB cartridge format for Game Boy
     */
    OUTPUT_FILE_TYPE_GB = 13,

    /**
     * COM executable for IBM PC / MS-DOS
     */
    OUTPUT_FILE_TYPE_COM = 14,

    /**
     * VZ program/tape format for VTech VZ200
     */
    OUTPUT_FILE_TYPE_VZ = 15,

    /**
     * Format for Olivetti Prodest PC128 with SDDRIVE interface
     */
    OUTPUT_FILE_TYPE_SDDRIVE = 16,

    /**
     * DSK disk image with BASIC loader (Coco 1/2/3)
     */
    OUTPUT_FILE_TYPE_DSK_OLD = 17,

    /**
     * DSK disk image with LM loader (Coco 1/2/3)
     */
    OUTPUT_FILE_TYPE_DSK_NEW = 18

} OutputFileType;

/**
 * @brief Kind of peephole optimization stage
 *
 * This enumeration defines the distinct types of passes that make up the 
 * peephole optimization phase in ugBASIC, distinguishing between local 
 * rewrites of instruction sequences and the analysis and reorganization 
 * of variables.
 */
typedef enum _PeepHoleOptimizationKind {

    /**
     * Applies local substitution or simplification rules to short, adjacent sequences 
     * of generated instructions, reducing redundancies or suboptimal code.
     */
    PEEPHOLE = 1, 

    /**
     * Identifies and eliminates variables that are no longer read or used, 
     * freeing up memory space, registers, or other dedicated storage areas.
     */
    DEADVARS = 2, 

    /**
     * Performs an initial variable relocation pass, repositioning variables to 
     * improve their allocation or memory layout.
     */
    RELOCATION1 = 3, 

    /**
     * Performs a second variable relocation pass, useful for refining the placement 
     * of variables following modifications or deletions that occurred during previous 
     * steps.
     */
    RELOCATION2 = 4

} PeepHoleOptimizationKind;

/**
 * @brief Type of animations
 *
 * This enumeration defines the playback modes for an animation, distinguishing 
 * between single execution, back-and-forth oscillation, and cyclic repetition.
 */
typedef enum _AnimationType {

    /**
     * Plays the frames once from start to finish and stops at the final state.
     */
    AT_SIMPLE = 0, 

    /**
     * Plays the animation to the end, then reverses direction to return toward 
     * the beginning (repeating this oscillation).
     */
    AT_BOUNCE = 1, 

    /**
     * Restarts from the beginning upon reaching the final frame, maintaining a 
     * continuous progression in the same direction.
     */
    AT_LOOP = 2

} AnimationType;

/**
 * @brief Type of gamma correction
 *
 * This enumeration defines the gamma correction options applicable to color palettes, 
 * allowing for the correction to be disabled or for one of two available algorithms 
 * to be selected.
 */
typedef enum _GammaCorrection {

    /**
     * Leaves the palette values ​​unchanged, without applying any gamma correction curve.
     */
    GAMMA_CORRECTION_NONE = 0,

    /**
     * Applies the gamma correction variant implemented by Samuel Devulder, 
     * suitable for remapping the brightness or color response of the palette 
     * according to his model. 
     */
    GAMMA_CORRECTION_TYPE1 = 1,

    /**
     * Applies the gamma correction variant implemented by Dino Florenzi, offering 
     * a distinct alternative for transforming the palette colors. 
     */
    GAMMA_CORRECTION_TYPE2 = 2

} GammaCorrection;

/**
 * @brief Type of configurable hardware
 *
 * This enumeration maps keywords that identify hardware components or platforms 
 * for which specific configuration parameters can be set within the system or 
 * compiler.
 */
typedef enum _HardwareName {

    /**
     * Identifies the Game Master Cartridge, allowing for the association of 
     * options or behaviors specific to this expansion/audio peripheral.
     */
    HN_GMC = 1,

    /**
     * Identifies the Texas Instruments SN76489 sound chip, useful for 
     * configuring parameters related to sound synthesis or the PSG 
     * (Programmable Sound Generator) audio chip.
     */
    HN_SN76489 = 2,

    /**
     * Identifies the ColecoVision console, enabling the configuration of 
     * parameters specific to this hardware system.
     */
    HN_COLECO = 2,

} HardwareName;

/**
 * @brief Type of configurable parameter
 *
 * This enumeration maps keywords that identify parameters
 * for which specific configuration value can be set within a specific hardware
 * on system or compiler.
 */
typedef enum _HardwareParameterName {

    /**
     * Configurable slot.
     */
    HPN_SLOT = 1,

    /**
     * Configurable address.
     */
    HPN_ADDRESS = 2,

    /**
     * Configurable cartridge.
     */
    HPN_CARTRIDGE = 3

} HardwareParameterName;

/**
 * @brief Type of configurable value (predefined)
 *
 * This enumeration maps keywords that identify predefined values
 * for which specific configuration parameters can be set within 
 * a specific hardware.
 */
typedef enum _HardwareOptionName {

    /**
     * <b>GAME CARTRIDGE</b>. On ColecoVision consoles, this configuration 
     * enables the introductory screen.
     */
    HPO_GAME = 1, //    CARTRIDGE GAME

    /**
     * <b>TEST CARTRIDGE</b>. On ColecoVision consoles, this configuration 
     * disable the introductory screen.
     */
    HPO_TEST = 2  //    CARTRIDGE TEST

} HardwareOptionName;

/**
 * @brief Type of audio device
 *
 * This enumeration maps keywords that identify audio components or hardware.
 */

typedef enum _AudioDeviceName {

    /**
     * Identifies the Texas Instruments SN76489 sound chip, useful for 
     * configuring parameters related to sound synthesis or the PSG 
     * (Programmable Sound Generator) audio chip.
     */
    ADN_SN76489 = 1,

    /**
     * Identifies the POKEY (Pot Keyboard Integrated Circuit), Atari's 
     * classic 1979 sound and I/O chip—designed by Doug Neubauer—that 
     * powered audio on Atari 8-bit computers, the Atari 5200, select 
     * Atari 7800 cartridges, and numerous 1980s arcade cabin.
     */
    ADN_POKEY = 2,

    /**
     * The SID (Sound Interface Device) chip, designed by Bob Yannes for 
     * MOS Technology in the early 1980s, is the built-in sound synthesizer 
     * for the Commodore 64 (as well as other Commodore models such as the 
     * C128, CBM-II, and MAX Machine).
     */
    ADN_SID = 3,

    /**
     * One bit audio DAC on Coco computers.
     */
    ADN_DAC1 = 4,

    /**
     * The General Instrument AY-3-8910 (often abbreviated as AY8910) is a 
     * 3-voice PSG (Programmable Sound Generator) audio chip designed in 1978, 
     * which became one of the primary sound sources for arcade video games and 
     * home computers in the 1980s.
     */
    ADN_AY8910 = 5,

    /**
     * The MOS Technology TED chip (Text Editing Device, designated 7360/8360) 
     * included a very simple 2-channel sound generator designed for the 
     * budget-friendly Commodore 16 and Plus/4 computers.
     */
    ADN_TED = 6,

    /**
     * The MOS VIC chip (Video Interface Chip — models 6560 NTSC and 6561 PAL), 
     * found in the Commodore VIC-20, handles both graphics and a basic 4-channel 
     * audio section.
     */
    ADN_VIC1 = 6

} AudioDeviceName;

/**
 * @brief Type of FUJINET integration
 *
 * This enumeration represent the integration level or channel used to communicate 
 * with FujiNet hardware, allowing for a choice between operating system routines, 
 * direct port/interface access, or serial bus abstraction.
 */

 typedef enum _FujiNetDefine {
    
    /**
     * Delegates communication to HDB-DOS operating system routines, simplifying 
     * integration in cases where the operating system already exposes services for 
     * the unit/interface.
     */
    FN_HDBDOS = 1,

    /**
     * Provides direct access to the Becker port (when present)—typically used in 
     * emulated environments or with compatible interfaces—to facilitate low-latency 
     * data exchange.
     */
    FN_BECKER = 2,

    /**
     * Communicates directly with the RS-232 serial port (if available on the target), 
     * bypassing higher-level abstraction layers.
     */
    FN_SERIAL = 3,

    /**
     * Utilizes the Atari's abstract SIO serial interface, leveraging the platform's 
     * standard serial bus to route commands and data to FujiNet.
     */
    FN_SIO = 4

} FujiNetDefine;

/**
 * @brief Type of data and variables
 * 
 * This enumeration catalogs all the primitive types (and basic type categories) 
 * of the ugBASIC language. It enables the compiler, the semantic analyzer, and 
 * the code generators for various targets to identify the size, signedness, 
 * memory representation, and conversion rules for any given variable or expression.
 * It allows for verifying compatibility between operands in expressions, determining the 
 * resulting type, and applying necessary explicit or implicit conversions (casts).
 * Finally, it associates each primitive type with its size in bytes, byte order 
 * (endianness), and the specific runtime routines required for the target architecture. 
 * In addition to numeric and textual types (`BYTE`, `WORD`, `STRING`, etc.), it allows 
 * for the classification of complex types—including those oriented toward graphics—as 
 * well as data structures managed by the language.
 */
typedef enum _VariableType {

    /** 
     * Single unsigned byte (8 bit) 
     */
    VT_BYTE = 1,
    /** 
     * Single signed byte (7 bit w / 2 complement) 
     */
    VT_SBYTE = 2,

    /** 
     * Single unsigned word (16 bit) 
     */
    VT_WORD = 3,
    /** 
     * Single signed word (15 bit w / 2 complement) 
     */
    VT_SWORD = 4,

    /** 
     * Single unsigned double word (32 bit) 
     */
    VT_DWORD = 5,

    /** 
     * Single signed double word (31 bit w / 2 complement) 
     */
    VT_SDWORD = 6,

    /** 
     * Memory address (16 bit) 
     */
    VT_ADDRESS = 7,

    /** 
     * Ordinate or abscissa (8 bit or 16 bit) 
     */
    VT_POSITION = 8,

    /** 
     * Color index (8 bit) 
     */
    VT_COLOR = 9,

    /** 
     * Strings (static) 
     */
    VT_STRING = 10,

    /** 
     * Static buffer of a specific size 
     */
    VT_BUFFER = 11,

    /** 
     * Array of any kind 
     */
    VT_TARRAY = 12,

    /** 
     * Strings (dynamic) 
     */
    VT_DSTRING = 13,

    /** 
     * IMAGE (static picture)
     */
    VT_IMAGE = 15,

    /** 
     * THREAD ID 
     */
    VT_THREAD = 16,

    /** 
     * IMAGES / ATLAS (static pictures) + optional tile set attached 
     */
    VT_IMAGES = 17,

    /** 
     * CHAR (printable character) 
     */
    VT_CHAR = 18,

    /** 
     * SPRITE (basic hardware movable objects) 
     */
    VT_SPRITE = 19,

    /** 
     * TILE (basic character sized graphic) 
     */
    VT_TILE = 20,

    /** 
     * TILES (rectagled group of character sized graphics) 
     */
    VT_TILES = 21,

    /** 
     * TILESET (a set of tiles) 
     */
    VT_TILESET = 22,

    /** 
     * SEQUENCE (a set of images) 
     */
    VT_SEQUENCE = 23,

    /** 
     * MUSIC (a [piece of] music) 
     */
    VT_MUSIC = 24,

    /** 
     * BLIT (blit definition) 
     */
    VT_BLIT = 25,

    /** 
     * FLOAT (floating point) 
     */
    VT_FLOAT = 26,

    /** 
     * TILEMAP 
     */
    VT_TILEMAP = 27,

    /** 
     * BIT 
     */
    VT_BIT = 28,

    /** 
     * MSPRITE (multi hardware movable objects) 
     */
    VT_MSPRITE = 29,

    /** 
     * DOJOKA (handle of logged dojo connection) 
     */
    VT_DOJOKA = 30,

    /** 
     * IMAGEREF 
     */
    VT_IMAGEREF = 31,

    /** 
     * PATH 
     */
    VT_PATH = 32,

    /** 
     * VECTOR
     */
    VT_VECTOR2 = 33,

    /** 
     * TYPE 
     */
    VT_TYPE = 34,

    /** 
     * NUMBER 
     */
    VT_NUMBER = 35,

    /** 
     * COMPILED IMAGE 
     */
    VT_COMPILED_IMAGE = 36,

    /** 
     * COMPILED IMAGES / COMPILED ATLAS
     */
    VT_COMPILED_IMAGES = 37,

    /** 
     * COMPILED SEQUENCE 
     */
    VT_COMPILED_SEQUENCE = 38,

    /** 
     * MOVIE 
     */
    VT_MOVIE = 39,

    /** 
     * SAMPLES 
     */
    VT_SAMPLES = 40

} VariableType;

/**
 * @brief Type of font to be used
 * 
 * This enumeration defines the various schemes or character sets available for 
 * fonts in ugBASIC, allowing for the selection or identification of the mapping 
 * type and glyphs based on specific graphical, memory, or target-platform compatibility
 * requirements.
 */
 
 typedef enum _FontSchema {
    /**
     * Refers to a font that is already included or directly available, requiring 
     * no additional loading or configuration.
     */
    FONT_SCHEMA_EMBEDDED = 0,

    /**
     * Represents the default standard font available for the given context 
     * or target platform.
     */
    FONT_SCHEMA_STANDARD = 1,

    /**
     * Includes uppercase letters and semi-graphic characters (similar to the scheme 
     * used by the Commodore family), useful for user interfaces or block/quadrant-based 
     * graphics.
     */
    FONT_SCHEMA_SEMIGRAPHIC = 2,

    /**
     * Provides an extended set that includes both uppercase and lowercase characters.
     */
    FONT_SCHEMA_COMPLETE = 3,

    /**
     * Restricts the font to alphabetic characters only, reducing memory footprint 
     * when numbers, punctuation, or symbols are not required.
     */
    FONT_SCHEMA_ALPHA = 4,

    /**
     * Contains exclusively characters from the ASCII set, ensuring compatibility with 
     * standard text and corresponding symbols.
     */
    FONT_SCHEMA_ASCII = 5,

    /**
     * Default font schema.
     */
    FONT_DEFAULT_SCHEMA = FONT_SCHEMA_EMBEDDED

} FontSchema;

/**
 * @brief Type of memory areas
 * 
 * This enumeration describes the access and initialization modes for memory areas 
 * defined in ugBASIC. It assists the compiler and the code generators for various 
 * target platforms in determining how to address, unlock, or populate each specific 
 * memory zone.
 */
typedef enum _MemoryAreaType {

    /**
     * Indicates a memory area that can be accessed directly, without any specific 
     * constraints or preliminary operations (such as bank switching, interacting 
     * with control registers, or unlocking). 
     */
    MAT_DIRECT = 1,

    /**
     * Indicates an area that requires a preparatory operation—such as selecting a 
     * memory bank, activating a window, or switching memory mappings—before it can 
     * be read from or written to.
     */
    MAT_GATED = 2,

    /**
     * Indicates a memory area that is freely accessible but cannot have data loaded 
     * into it during program startup/initialization; any content must be written 
     * or copied into it at runtime.
     */
    MAT_RAM = 3

} MemoryAreaType;

/**
 * @brief Type of constants
 *
 * The enumeration classifies the various types of constants handled by ugBASIC during 
 * analysis, internal representation, and code generation. It allows the compiler to 
 * distinguish how numeric or textual constants should be typed, stored, and emitted.
 */
typedef enum _ConstantType {

    /**
     * Identifies an integer numeric constant; useful for integer values used in 
     * expressions, addresses, indices, or compilation parameters.
     */
    CT_INTEGER = 0,         // integer

    /**
     * Identifies a string (textual) constant, which requires character handling, 
     * encoding/mapping for the target platform, and allocation or emission as 
     * static textual/string data.
     */
    CT_STRING = 1,          // string

    /**
     * Identifies a floating-point numeric constant, handled using specific 
     * representations and routines—or formats—dedicated to decimal/floating-point 
     * numbers within the compiler.
     */
    CT_FLOAT = 2            // float

} ConstantType;

/**
 * @brief Type of floating point precision
 */
typedef enum _FloatTypePrecision {

    /**
     * Fast representation (up to 24 bit)
     */
    FT_FAST = 0,

    /**
     * Single precision representation (up to 32 bit)
     */
    FT_SINGLE = 1

} FloatTypePrecision;

/**
 * @brief Type of trigonometric angle metric
 */
typedef enum _FloatTypeAngle {

    /**
     * Radiants
     */
    FT_RADIAN = 0,

    /**
     * Degrees
     */
    FT_DEGREE = 1

} FloatTypeAngle;

/**
 * @brief Types of conditional jumps supported.
 *
 * This enumeration classifies the various forms of conditional jumps or 
 * branching supported by ugBASIC, allowing the compiler to distinguish the 
 * semantics of each construct during analysis, flow control, labeling, and 
 * target code generation.
 */
typedef enum _ConditionalType {

    /** 
     * Identifies `IF ... THEN ... ENDIF` conditional constructs (including variants with 
     * `ELSE` or `ELSEIF`), which are based on the evaluation of one or more Boolean or 
     * relational conditions. 
     */
    CT_IF = 0,

    /** 
     * Identifies the computed conditional jump `ON expr GOTO label1, label2, ...`, which 
     * selects a jump destination (`Label`) based on the value of the expression. 
     */
    CT_ON_GOTO = 1,

    /** 
     * Identifies the indexed subroutine call `ON expr GOSUB sub1, sub2, ...`; this is 
     * analogous to `ON ... GOTO`, but includes a return mechanism (via `RETURN`) that 
     * utilizes the target's stack or execution flow. 
     */
    CT_ON_GOSUB = 2,

    /** 
     * Identifies the indexed conditional invocation of procedures via `ON expr PROC proc1, 
     * proc2, ...`, selecting the specific procedure to call based on the value of the 
     * expression. */
    CT_ON_PROC = 3,

    /** 
     * Identifies a multi-way branch (`SELECT ... CASE ...`, optionally including a 
     * default case) that compares a control expression against one or more specific 
     * cases or ranges. 
     */
    CT_SELECT_CASE = 4

} ConditionalType;

/**
 * @brief Types of loop
 *
 * This enumeration classifies the various forms of loop supported by ugBASIC.
 */
typedef enum _LoopType {

    /**
     * Identifies `DO ... LOOP` loops.
     */
    LT_DO = 0,

    /**
     * Identifies `WHILE ... WEND` loops.
     */
    LT_WHILE = 1,

    /**
     * Identifies `REPEAT ... UNTIL` loops.
     */
    LT_REPEAT = 2,

    /**
     * Identifies `FOR ... NEXT` loops.
     */
    LT_FOR = 3,

    /**
     * Identifies `FOR ... NEXT (multithread)` loops.
     */
    LT_FOR_MT = 4,

    /**
     * Identifies `BEGIN...END GAMELOOP` loops.
     */
    LT_GAMELOOP = 5,

    /**
     * Identifies `LOOP...END LOOP` loops.
     */
    LT_LOOP = 6

} LoopType;

/**
 * @brief Prototype of RGB converter function
 *
 * This declaration defines a function pointer named `RgbConverterFunction` 
 * that represents a function that takes three integers (red, green, blue) as 
 * input and returns an integer (for example, a packed color value suitable 
 * for a specific target or device). Using a function pointer allows 
 * to decouple program's logic from the specific color format required by 
 * the target hardware or renderer.
 */
typedef int (*RgbConverterFunction)( int, int, int );

/**
 * @brief Types of COPPER operation
 *
 * This enumeration defines all the operations supported by a Copper list or 
 * sequence in ugBASIC. This system is designed for hardware targets that 
 * provide synchronized access to the raster position (or utilize a 
 * coprocessor/list-processing routine synchronized with the video beam).
 */
typedef enum _CopperOperation {

    /**
     * Performs a no-operation; useful for alignment, padding, or temporarily disabling 
     * a list entry without altering the system state or memory.
     */
    COP_NOP = 0,

    /**
     * Suspends or synchronizes the execution of the list until the video scan (raster) 
     * reaches the requested position (a specific line/coordinate or a defined mask). 
     */
    COP_WAIT = 1,

    /**
     * Assign an immediate/constant 8-bit value (`byte`) to a specified target 
     * location or register.
     */
    COP_STORE_BYTE = 2,

    /**
     * Assign an immediate/constant 16-bit value (`word`) to a specified target 
     * location or register.
     */
    COP_STORE_WORD = 3,

    /**
     * Assign an immediate/constant 32-bit value (`dword`) to a specified target 
     * location or register.
     */
    COP_STORE_DWORD = 4,

    /**
     * Copy 8-bit (`byte`) data from a source to a specific destination location.
     */
    COP_MOVE_BYTE = 5,

    /**
     * Copy 16-bit (`word`) data from a source to a specific destination location.
     */
    COP_MOVE_WORD = 6,

    /**
     * Copy 32-bit (`dword`) data from a source to a specific destination location.
     */
    COP_MOVE_DWORD = 7,

    /**
     * Updates the screen border color during the scan cycle.
     */
    COP_COLOR_BORDER = 8,

    /**
     * Updates the screen background color at the current scan position.
     */
    COP_COLOR_BACKGROUND = 9,

    /**
     * Sets a generic palette register, sprite, or any graphical element 
     * other than the border or background.
     */
    COP_COLOR = 10

} CopperOperation;

/**
 * @brief Data type for generic byte oriented memory block.
 */
typedef unsigned char MemoryBlock;

/**
 * @brief Type of control key.
 *
 * This enumeration defines the control keys (modifiers) that a program can detect while 
 * running on various target platforms. Although the language provides a consistent set of 
 * symbolic constants, actual detection depends on the underlying hardware and system: ugBASIC 
 * will not detect a key if the target platform does not support it or does not expose it.
 * Every home computer, console, or system supported by ugBASIC has its own unique keyboard 
 * layout and handling mechanism. A valid `ControlKey` value may remain inactive on platforms 
 * that lack the corresponding key or its associated scan line. Certain modifiers (such 
 * as `SHIFT_CAPSLOCK` or `SHIFT_CONTROL`) may have implementation-specific nuances depending on
 * the target—for example, requiring software-based state tracking or the physical pressing of 
 * an associated key.
 */
typedef enum _ControlKey {

    /**
     * Left SHIFT (detected only if supported by the target's keyboard matrix or driver).
     */
    SHIFT_LEFT = 1,

    /**
     * Right SHIFT (on some machines or configurations, this may not be distinguishable or may not exist).
     */
    SHIFT_RIGHT = 2,

    /**
     * CONTROL (left or right, covers both sides; on some targets, the CTRL key is only detected 
     * in combination with other keys or when a key is pressed).
     */
    SHIFT_CAPSLOCK = 4,

    /**
     * CAPS LOCK (on some targets, detection is handled entirely at the software level).
     */
    SHIFT_CONTROL = 8,

    /**
     * Left ALT (depends on the physical availability and mapping of the key on the target).
     */
    SHIFT_LEFT_ALT = 16,

    /**
     * Right ALT (depends on the physical availability and mapping of the key on the target).
     */
    SHIFT_RIGHT_ALT = 32

} ControlKey;

/**
 * @brief Status of a thread
 *
 * This enumeration tracks the possible lifecycle states of a thread. 
 * In ugBASIC, cooperative concurrency on resource-constrained platforms 
 * is based on protothreads, which allow for lightweight concurrent execution 
 * without allocating a dedicated stack for each thread. A new thread begins 
 * in the `PROTOTHREAD_STATUS_WAITING` state and transitions to 
 * `PROTOTHREAD_STATUS_RUNNING` when it is scheduled. During execution, it 
 * may yield control—entering the `PROTOTHREAD_STATUS_YIELDED` state—or become 
 * blocked in the `PROTOTHREAD_STATUS_PAUSED` state until the expected external 
 * event occurs. Upon the natural completion of its task, it assumes the 
 * `PROTOTHREAD_STATUS_ENDED` state; if a fatal error occurs, it transitions 
 * to `PROTOTHREAD_STATUS_EXITED`.
 */
typedef enum _ProtothreadStatus {

    /**
     * Waiting to start - the thread has just been created and has not 
     * yet begun execution.
     */
    PROTOTHREAD_STATUS_WAITING = 0,

    /**
     * Executing - the thread is active and is currently executing 
     * its instructions.
     */
    PROTOTHREAD_STATUS_RUNNING = 1,

    /**
     * Temporarily suspended - the thread has yielded control and 
     * is waiting to resume execution.
     */
    PROTOTHREAD_STATUS_YIELDED = 2,

    /** 
     * Terminated due to error - execution has stopped abnormally 
     * due to an error.
     */
    PROTOTHREAD_STATUS_EXITED = 3,

    /**
     * Terminated normally - the thread has completed its execution path.
     */
    PROTOTHREAD_STATUS_ENDED = 4,

    /**
     * Suspended due to an external event - the thread is halted, 
     * waiting for an external event to occur.
     */
    PROTOTHREAD_STATUS_PAUSED = 5

} ProtothreadStatus;

/**
 * @brief Flags for image(s) loading
 */
typedef enum _FlagImage {

    /**
     * Flip horizontally.
     */
    FLAG_FLIP_X = 1,

    /**
     * Flip vertically.
     */
    FLAG_FLIP_Y = 2,

    /**
     * Roll horizontally.
     */
    FLAG_ROLL_X = 4,

    /**
     * Overlay for transparent images.
     */
    FLAG_OVERLAYED = 8,

    /**
     * Roll vertically.
     */
    FLAG_ROLL_Y = 16,

    /**
     * Transparent image.
     */
    FLAG_TRANSPARENCY = 32,

    /**
     * Exact palette extraction.
     */
    FLAG_EXACT = 128,

    /**
     * Compressed image (using MSC1/RLE).
     */
    FLAG_COMPRESSED = 256,

    /**
     * Load / paint the image using original palette.
     */
    FLAG_WITH_PALETTE = 512

} FlagImage;

/**
 * @brief Flag(s) for sprite definition
 */
typedef enum _FlagSprite {

    /**
     * Enable multicolor.
     */
    SPRITE_FLAG_MULTICOLOR = 0x8000,

    /**
     * Enable monocolor.
     */
    SPRITE_FLAG_MONOCOLOR = 0x4000,

    /**
     * Enable vertical expansion.
     */
    SPRITE_FLAG_EXPAND_VERTICAL = 0x2000,

    /**
     * Disable vertical expansion.
     */
    SPRITE_FLAG_COMPRESS_VERTICAL = 0x1000,

    /**
     * Enable horizontal expansion.
     */
    SPRITE_FLAG_EXPAND_HORIZONTAL = 0x0800,

    /**
     * Disable horizontal expansion.
     */
    SPRITE_FLAG_COMPRESS_HORIZONTAL = 0x0400,

    /**
     * Set transparency color for the sprite.
     */
    SPRITE_FLAG_TRANSPARENCY_COLOR = 0x0200

} FlagSprite;

/**
 * @brief Types of instruments
 */
typedef enum _InstrumentType {

    IMF_INSTRUMENT_EXPLOSION        		 = 0x00,
    IMF_INSTRUMENT_ACOUSTIC_GRAND_PIANO		 = 0x01,
    IMF_INSTRUMENT_BRIGHT_ACOUSTIC_PIANO	 = 0x02,
    IMF_INSTRUMENT_ELECTRIC_GRAND_PIANO		 = 0x03,
    IMF_INSTRUMENT_HONKY_TONK_PIANO			 = 0x04,
    IMF_INSTRUMENT_ELECTRIC_PIANO1			 = 0x05,
    IMF_INSTRUMENT_ELECTRIC_PIANO2			 = 0x06,
    IMF_INSTRUMENT_HARPSICHORD				 = 0x07,
    IMF_INSTRUMENT_CLAVI					 = 0x08,
    IMF_INSTRUMENT_CELESTA					 = 0x09,
    IMF_INSTRUMENT_GLOCKENSPIEL				 = 0x0A,
    IMF_INSTRUMENT_MUSIC_BOX				 = 0x0B,
    IMF_INSTRUMENT_VIBRAPHONE				 = 0x0C,
    IMF_INSTRUMENT_MARIMBA					 = 0x0D,
    IMF_INSTRUMENT_XYLOPHONE				 = 0x0E,
    IMF_INSTRUMENT_TUBULAR_BELLS			 = 0x0F,
    IMF_INSTRUMENT_DULCIMER					 = 0x10,
    IMF_INSTRUMENT_DRAWBAR_ORGAN			 = 0x11,
    IMF_INSTRUMENT_PERCUSSIVE_ORGAN			 = 0x12,
    IMF_INSTRUMENT_ROCK_ORGAN				 = 0x13,
    IMF_INSTRUMENT_CHURCH_ORGAN				 = 0x14,
    IMF_INSTRUMENT_REED_ORGAN				 = 0x15,
    IMF_INSTRUMENT_ACCORDION				 = 0x16,
    IMF_INSTRUMENT_HARMONICA				 = 0x17,
    IMF_INSTRUMENT_TANGO_ACCORDION			 = 0x18,
    IMF_INSTRUMENT_ACOUSTIC_GUITAR_NYLON	 = 0x19,
    IMF_INSTRUMENT_ACOUSTIC_GUITAR_STEEL	 = 0x1A,
    IMF_INSTRUMENT_ELECTRIC_GUITAR_JAZZ		 = 0x1B,
    IMF_INSTRUMENT_ELECTRIC_GUITAR_CLEAN	 = 0x1C,
    IMF_INSTRUMENT_ELECTRIC_GUITAR_MUTED	 = 0x1D,
    IMF_INSTRUMENT_OVERDRIVEN_GUITAR		 = 0x1E,
    IMF_INSTRUMENT_DISTORTION_GUITAR		 = 0x1F,
    IMF_INSTRUMENT_GUITAR_HARMONICS			 = 0x20,
    IMF_INSTRUMENT_ACOUSTIC_BASS			 = 0x21,
    IMF_INSTRUMENT_ELECTRIC_BASS_FINGER		 = 0x22,
    IMF_INSTRUMENT_ELECTRIC_BASS_PICK		 = 0x23,
    IMF_INSTRUMENT_FRETLESS_BASS			 = 0x24,
    IMF_INSTRUMENT_SLAP_BASS_1				 = 0x25,
    IMF_INSTRUMENT_SLAP_BASS_2				 = 0x26,
    IMF_INSTRUMENT_SYNTH_BASS_1				 = 0x27,
    IMF_INSTRUMENT_SYNTH_BASS_2				 = 0x28,
    IMF_INSTRUMENT_VIOLIN					 = 0x29,
    IMF_INSTRUMENT_VIOLA					 = 0x2A,
    IMF_INSTRUMENT_CELLO					 = 0x2B,
    IMF_INSTRUMENT_CONTRABASS				 = 0x2C,
    IMF_INSTRUMENT_TREMOLO_STRINGS			 = 0x2D,
    IMF_INSTRUMENT_PIZZICATO_STRINGS		 = 0x2E,
    IMF_INSTRUMENT_ORCHESTRAL_HARP			 = 0x2F,
    IMF_INSTRUMENT_TIMPANI					 = 0x30,
    IMF_INSTRUMENT_STRING_ENSEMBLE_1		 = 0x31,
    IMF_INSTRUMENT_STRING_ENSEMBLE_2		 = 0x32,
    IMF_INSTRUMENT_SYNTHSTRINGS_1			 = 0x33,
    IMF_INSTRUMENT_SYNTHSTRINGS_2			 = 0x34,
    IMF_INSTRUMENT_CHOIR_AAHS				 = 0x35,
    IMF_INSTRUMENT_VOICE_OOHS				 = 0x36,
    IMF_INSTRUMENT_SYNTH_VOICE				 = 0x37,
    IMF_INSTRUMENT_ORCHESTRA_HIT			 = 0x38,
    IMF_INSTRUMENT_TRUMPET					 = 0x39,
    IMF_INSTRUMENT_TROMBONE					 = 0x3A,
    IMF_INSTRUMENT_TUBA						 = 0x3B,
    IMF_INSTRUMENT_MUTED_TRUMPET			 = 0x3C,
    IMF_INSTRUMENT_FRENCH_HORN				 = 0x3D,
    IMF_INSTRUMENT_BRASS_SECTION			 = 0x3E,
    IMF_INSTRUMENT_SYNTHBRASS_1				 = 0x3F,
    IMF_INSTRUMENT_SYNTHBRASS_2				 = 0x40,
    IMF_INSTRUMENT_SOPRANO_SAX				 = 0x41,
    IMF_INSTRUMENT_ALTO_SAX					 = 0x42,
    IMF_INSTRUMENT_TENOR_SAX				 = 0x43,
    IMF_INSTRUMENT_BARITONE_SAX				 = 0x44,
    IMF_INSTRUMENT_OBOE						 = 0x45,
    IMF_INSTRUMENT_ENGLISH_HORN				 = 0x46,
    IMF_INSTRUMENT_BASSOON					 = 0x47,
    IMF_INSTRUMENT_CLARINET					 = 0x48,
    IMF_INSTRUMENT_PICCOLO					 = 0x49,
    IMF_INSTRUMENT_FLUTE					 = 0x4A,
    IMF_INSTRUMENT_RECORDER					 = 0x4B,
    IMF_INSTRUMENT_PAN_FLUTE				 = 0x4C,
    IMF_INSTRUMENT_BLOWN_BOTTLE				 = 0x4D,
    IMF_INSTRUMENT_SHAKUHACHI				 = 0x4E,
    IMF_INSTRUMENT_WHISTLE					 = 0x4F,
    IMF_INSTRUMENT_OCARINA					 = 0x50,
    IMF_INSTRUMENT_LEAD_1_SQUARE			 = 0x51,
    IMF_INSTRUMENT_LEAD_2_SAWTOOTH			 = 0x52,
    IMF_INSTRUMENT_LEAD_3_CALLIOPE			 = 0x53,
    IMF_INSTRUMENT_LEAD_4_CHIFF				 = 0x54,
    IMF_INSTRUMENT_LEAD_5_CHARANG			 = 0x55,
    IMF_INSTRUMENT_LEAD_6_VOICE				 = 0x56,
    IMF_INSTRUMENT_LEAD_7_FIFTHS			 = 0x57,
    IMF_INSTRUMENT_LEAD_8_BASS_LEAD			 = 0x58,
    IMF_INSTRUMENT_PAD_1_NEW_AGE			 = 0x59,
    IMF_INSTRUMENT_PAD_2_WARM				 = 0x5A,
    IMF_INSTRUMENT_PAD_3_POLYSYNTH			 = 0x5B,
    IMF_INSTRUMENT_PAD_4_CHOIR				 = 0x5C,
    IMF_INSTRUMENT_PAD_5_BOWED				 = 0x5D,
    IMF_INSTRUMENT_PAD_6_METALLIC			 = 0x5E,
    IMF_INSTRUMENT_PAD_7_HALO				 = 0x5F,
    IMF_INSTRUMENT_PAD_8_SWEEP				 = 0x60,
    IMF_INSTRUMENT_FX_1_RAIN				 = 0x61,
    IMF_INSTRUMENT_FX_2_SOUNDTRACK			 = 0x62,
    IMF_INSTRUMENT_FX_3_CRYSTAL				 = 0x63,
    IMF_INSTRUMENT_FX_4_ATMOSPHERE			 = 0x64,
    IMF_INSTRUMENT_FX_5_BRIGHTNESS			 = 0x65,
    IMF_INSTRUMENT_FX_6_GOBLINS				 = 0x66,
    IMF_INSTRUMENT_FX_7_ECHOES				 = 0x67,
    IMF_INSTRUMENT_FX_8_SCI_FI				 = 0x68,
    IMF_INSTRUMENT_SITAR					 = 0x69,
    IMF_INSTRUMENT_BANJO					 = 0x6A,
    IMF_INSTRUMENT_SHAMISEN					 = 0x6B,
    IMF_INSTRUMENT_KOTO						 = 0x6C,
    IMF_INSTRUMENT_KALIMBA					 = 0x6D,
    IMF_INSTRUMENT_BAG_PIPE					 = 0x6E,
    IMF_INSTRUMENT_FIDDLE					 = 0x6F,
    IMF_INSTRUMENT_SHANAI					 = 0x70,
    IMF_INSTRUMENT_TINKLE_BELL				 = 0x71,
    IMF_INSTRUMENT_AGOGO					 = 0x72,
    IMF_INSTRUMENT_STEEL_DRUMS				 = 0x73,
    IMF_INSTRUMENT_WOODBLOCK				 = 0x74,
    IMF_INSTRUMENT_TAIKO_DRUM				 = 0x75,
    IMF_INSTRUMENT_MELODIC_TOM				 = 0x76,
    IMF_INSTRUMENT_SYNTH_DRUM				 = 0x77,
    IMF_INSTRUMENT_REVERSE_CYMBAL			 = 0x78,
    IMF_INSTRUMENT_GUITAR_FRET_NOISE		 = 0x79,
    IMF_INSTRUMENT_BREATH_NOISE				 = 0x7A,
    IMF_INSTRUMENT_SEASHORE					 = 0x7B,
    IMF_INSTRUMENT_BIRD_TWEET				 = 0x7C,
    IMF_INSTRUMENT_TELEPHONE_RING			 = 0x7D,
    IMF_INSTRUMENT_HELICOPTER				 = 0x7E,
    IMF_INSTRUMENT_APPLAUSE					 = 0x7F,
    IMF_INSTRUMENT_GUNSHOT					 = 0x80

} InstrumentType;

/**
 * @brief Types of notes
 */
typedef enum _NoteType {

    IMF_NOTE_C      = 0x00,
    IMF_NOTE_CH     = 0x01,
    IMF_NOTE_D      = 0x02,
    IMF_NOTE_DH     = 0x03,
    IMF_NOTE_E      = 0x04,
    IMF_NOTE_F      = 0x05,
    IMF_NOTE_FH     = 0x06,
    IMF_NOTE_G      = 0x07,
    IMF_NOTE_GH     = 0x08,
    IMF_NOTE_A      = 0x09,
    IMF_NOTE_AH     = 0x0A,
    IMF_NOTE_B      = 0x0B,
    IMF_NOTE_COUNT  = 0x0C

} NoteType;

/**
 * @brief Types of octave
 */
typedef enum _OctaveType {

    IMF_OCTAVE_0    = 0x00,
    IMF_OCTAVE_1    = 0x01,
    IMF_OCTAVE_2    = 0x02,
    IMF_OCTAVE_3    = 0x03,
    IMF_OCTAVE_4    = 0x04,
    IMF_OCTAVE_5    = 0x05,
    IMF_OCTAVE_6    = 0x06,
    IMF_OCTAVE_7    = 0x07,
    IMF_OCTAVE_8    = 0x08,
    IMF_OCTAVE_9    = 0x09

} OctaveType;

/**
 * @brief Types of DOJO commands
 */
typedef enum _DojoCommandType {

    DOJO_CMD_PING         = 0x00,
    DOJO_CMD_CREATE_PORT  = 0x01,
    DOJO_CMD_OPEN_PORT    = 0x02,
    DOJO_CMD_SELECT_PORT  = 0x03,
    DOJO_CMD_PUT_MESSAGE  = 0x04,
    DOJO_CMD_PEEK_MESSAGE = 0x05,
    DOJO_CMD_GET_MESSAGE  = 0x06

} DojoCommandType;

#endif