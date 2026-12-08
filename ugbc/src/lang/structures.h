#ifndef __UGBASICSTRUCTURES__
#define __UGBASICSTRUCTURES__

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
 * @brief Structure of a single bank
 *
 * This data structure models a single memory bank, managed by the compiler during 
 * the code/data generation and allocation phase for the target platform. Through 
 * the `next` pointer, these banks are organized into a singly linked list, allowing 
 * the system to traverse, inventory, and sequentially allocate available memory regions.
 * This structure enables ugBASIC to precisely track the occupancy of each bank without 
 * relying on a single, fixed layout; it manages both directly addressable banks and 
 * expanded or switched banks—accessed via memory windows—within a single, unified model.
 */

typedef struct _Bank {

    /** 
     * Unique identification of the bank (mostly sequential)
     */
    int id;

    /** 
     * The name serves as a symbolic identifier for the bank.
     **/
    char * name;

    /** 
     * The starting address of the memory bank.
     **/
    int address;

    /** 
     * An optional filename allows the bank to be linked to an external 
     * file—such as a binary file or an asset—that is loaded or 
     * generated specifically for that bank. */
    char *filename;

    /** 
     * Capacity of the bank (in bytes)
     **/
    int space;

    /** 
     * Remaining size (in bytes) 
     */
    int remains;

    /** 
     * The offset within the resident RAM indicates where the bank (or its image) 
     * is located relative to the compiler's resident RAM buffer or space. */
    int baseAddress;

    /** 
     *   the actual buffer of bytes written to the bank. */
    char * data;

    /** 
     * This is an internal offset used to reference or advance within the 
     * already populated content. */
    int bankAddress;

    /**
     * A pointer to an associated resident memory block links the bank to a 
     * staging area in resident RAM. This is used when the bank is not directly
     * accessible or cannot be mapped in its entirety as a single view, serving 
     * as a transit or copy buffer.
     */
    int defaultResident;

    /** 
     * Link to the next bank (NULL if this is the last one) 
     */
    struct _Bank * next;

} Bank;

/**
 * @brief Structure of a single file inside a storage
 *
 * This data structure represents an individual file managed by the storage/loading 
 * system associated with the compiler and the target platform. The `next` pointer 
 * organizes these instances into a singly linked list, allowing for the cataloging, 
 * inspection, and sequential management of all files registered for a given program.
 * `FileStorage` centralizes — within a single data structure — both the link between 
 * the host and target environments, and the information required to manage content, 
 * size, and potential automatic loading into a variable. It maintains the same modular, 
 * linked-list-based approach already employed for other internal structures, such as 
 * `Bank`.
 */

typedef struct _FileStorage {

    /** 
     * Uniquely distinguishes each entry within the list, facilitating internal references, 
     * lookups, or associations during code generation and storage support. 
     */
    int id;

    /** 
     * Indicates the path or name of the file on the development computer (host) from which the 
     * compiler reads the source data or asset. 
     */
    char * sourceName;

    /** 
     * Specifies the name by which the file is identified or located on the target retro-computer 
     * (e.g., on a disk, cassette, cartridge, or any other mass storage device supported by the 
     * target); this may differ from the host filename due to format constraints or system-specific 
     * conventions. 
     */
    char * targetName;

    /** 
     * Records the file's length in bytes, which is useful for memory allocation, capacity checks, 
     * buffer management, and read/load operations. 
     */
    int size;

    /** 
     * Optionally links the entry to a program variable when the file is intended for automatic 
     * loading, allowing the compiler or runtime to map the loaded data directly to its 
     * designated destination. 
     */
    struct _Variable * variable;

    /** 
     * Stores the actual file data (the buffer/payload held in memory during compilation), ready 
     * to be included, packaged, or processed for the target. 
     */
    char * content;

    /** 
     *Link to the next file (NULL if this is the last one) 
     */
    struct _FileStorage * next;

} FileStorage;

/**
 * @brief Structure of a single storage
 *
 * This data structure models a file container (such as a storage medium or a 
 * storage image that groups together multiple `FileStorage` entries). The `next` 
 * pointer organizes these containers into a singly linked list, allowing the 
 * compiler to iterate through and sequentially manage all storage units defined 
 * for a given project or target. It operates at a higher hierarchical level than 
 * `FileStorage`: while `FileStorage` describes an individual file (including 
 * host/target names, size, an optional variable for automatic loading, and 
 * the payload), `Storage` groups multiple `FileStorage` instances into a single 
 * container — possessing its own identity, name, and associated file—while 
 * maintaining a linked-list structure consistent with other internal components 
 * of the compiler.
 */
typedef struct _Storage {

    /** 
     * Provides a definitive and unambiguous way to identify the container within the list; this is useful for internal references, associations, and the generation of code or storage images. 
     */
    int id;

    /** 
     * Assigns a symbolic or logical name to the container, making it easier to identify and organize the 
     * various archives or storage media used by the program. */
    char * name;

    /** 
     * Specifies the file associated with the container (for example, an image file or 
     * an archive on the host/target system that houses or represents the container itself)
    */
    char * fileName;

    /** 
     * Gathers and links the `FileStorage` instances contained within the archive (e.g., 
     * via the head of a linked list of `FileStorage` objects), 
     * defining which files belong to the container, their order, and their respective 
     * metadata/contents.
     */
    FileStorage * files;

    /** 
     * Link to the next storage (NULL if this is the last one) 
     */
    struct _Storage * next;

} Storage;

/**
 * @brief Structure of a single string storage for peephole optimization
 *
 * This structure represents a dynamic or preallocated text buffer used by 
 * peephole optimization routines to construct, manipulate, or rewrite 
 * portions of code or instructions, without the need to recalculate string 
 * length at every step or risk buffer overflows.
 */
struct _POBuffer {

    /**
     * Points to the memory area containing the sequence of characters currently 
     * being processed by the peephole routine; it includes a trailing null 
     * character (`'\0'`) so that it can be treated as a standard C string.
     */
    char *str;

    /**
     * Indicates the number of valid characters currently present in the string, 
     * excluding the trailing null terminator (`'\0'`); this allows for constant-time 
    * operations without the need to call `strlen`.
     */
    int   len;
    
    /**
     * Indicates the total size (in bytes/characters) available in the allocated buffer; 
     * it allows for checking how much space remains before memory needs to be reallocated 
     * or the output must be truncated.
     */
    int   cap;
};

/**
 * @brief Structure of a single string storage for peephole optimization
 */
typedef struct _POBuffer *POBuffer;

/**
 * @brief Structure of a single variable for peephole optimization
 *
 * This structure serves as a descriptor for a variable tracked by peephole 
 * optimization routines (such as those for unused variable analysis or 
 * relocation). It is organized as a node in a singly linked list, allowing 
 * for easy traversal of all variables known within the current context.
 */
struct _POVariable {

    /**
     * Points to the string that identifies the variable within the scope 
     * being analyzed by the peephole routines.
     */
    char *name;

    /**
     * Tracks how many times the variable is read during the execution or 
     * the sequence of instructions being examined.
     */
    int nb_read;

    /**
     * Tracks how many times the variable's value is assigned or modified.
     */
    int nb_write;

    /**
     * *Links the current node to the next element in the singly linked list 
     * (or is set to `NULL` if it is the last node).
     */
    struct _POVariable * next;
};

/**
 * @brief Structure of a single variable for peephole optimization
 */
typedef struct _POVariable POVariable;

/**
 * @brief Structure of a single (static) string
 *
 * This structure stores metadata and the content of static strings managed 
 * by ugBASIC in C. These are organized into a singly linked list, which 
 * facilitates scanning, deduplication, or outputting them into the 
 * data/constant tables of the compiled program.
 */
typedef struct _StaticString {

    /** 
     * Uniquely identifies each static string within the compiler or 
     * the generated module; this is useful for referencing the string 
     * via labels/symbols or for preventing duplication. 
     */
    int id;

    /** 
     * Points to the sequence of characters that constitutes the textual value 
     * of the static string. 
     */
    char * value;

    /**
     * Indicates the length of the string in characters/bytes, excluding the final 
     * null terminator (`'\0'`), allowing the data size to be known immediately without 
     * the need for recalculation.
     */
    int size;

    /** 
     * Links the current node to the next `StaticString` in the linked list (or is 
     * set to `NULL` if it is the final element in the list). 
     */
    struct _StaticString * next;

} StaticString;

/**
 * @brief Structure for a single hardware configuration parameter
 *
 * This structure represents a single hardware configuration parameter 
 * within a singly linked list. It allows each parameter to be associated 
 * with either a numerical and a textual representation, and enables 
 * traversal of the entire list of configured parameters.
 */
typedef struct _OptionParameterValue {

    /**
     * Identifies which hardware parameter is being configured (a key associated with the device or target).
     */
    HardwareParameterName          parameter;

    /**
     * Stores the value as an integer; useful for flags, addresses, encoded modes, 
     * or numerical thresholds used directly by the compiler or the generated code.
     */
    int                            value;

    /**
     * Stores the value as a string; useful for textual options, labels, or for preserving 
     * the original form as read from the configuration.
     */
    char *                         valueName;

    /** 
     * Links the current element to the next node in the singly linked list (or is set 
     * to `NULL` if it is the last element in the list). 
     */
    struct _OptionParameterValue * next;

} OptionParameterValue;

/**
 * @brief Structure for a valued configuration parameter
 *
 * This structure represents a single (and evaluated) hardware configuration parameter.
 */
typedef struct _OptionParameterValued {

    /**
     * Integer value for this parameter.
     */
    int value;

    /**
     * Is this parameter assigned statically?
     */
    int statically;

    /**
     * Is this parameter assigned dinamically?
     */
    int dynamically;

} OptionParameterValued;

/**
 * @brief Configuration parameters for Game Master Cartridge
 *
 * This structure keep the configuration for Game Master Cartridge.
 */
typedef struct _ConfigureGMCParameters {

    /**
     * Slot to be used to communicate with Game Master Cartridge
     */
    OptionParameterValued   slot;
 
} ConfigureGMCParameters;

/**
 * @brief Configuration parameters for Texas Instruments SN76489
 *
 * This structure keep the configuration for Texas Instruments SN76489.
 */
typedef struct _ConfigureSN76489Parameters {

    /**
     * Address to be used to communicate with Texas Instruments SN76489
     */
    OptionParameterValued   address;
 
} ConfigureSN76489Parameters;

/**
 * @brief Configuration parameters for ColecoVision
 *
 * This structure keep the configuration for ColecoVision
 */
typedef struct _ConfigureColecoParameters {

    /**
     * Must we show the initial screen on ColecoVision?
     */
    OptionParameterValued   cartridge;
 
} ConfigureColecoParameters;

/**
 * @brief Configuration parameters for various hardware
 *
 * This structure keep overall configurations
 */
typedef struct _ConfigureParameters {

    /**
     * Configuration parameters for Game Master Cartridge
     */
    ConfigureGMCParameters      gmc;

    /**
     * Configuration parameters for Texas Instruments SN76489
     */
    ConfigureSN76489Parameters  sn76489;

    /**
     * Configuration parameters for ColecoVision
     */
    ConfigureColecoParameters   coleco;

} ConfigureParameters;

/**
 * @brief Structure to store color components (red, green and blue)
 * 
 * This structure stores the color components (red, blue and green) 
 * of a pixel, 8 bits wide, with other additioanl data. This structure 
 * is used both to represent the retrocomputer palette and to process 
 * input data from image files.
 */
typedef struct _RGBi {

    /**
     * Red component
     */
    unsigned char red;

    /**
     * Green component
     */
    unsigned char green;

    /**
     * Blue component
     */
    unsigned char blue;

    /**
     * Alpha component (transparency, 0 = transparent, 255 = opaque)
     */
    unsigned char alpha;

    /**
     * Logical index of the color
     */
    unsigned char index;

    /**
     * Human readable description of the color
     */
    char description[64];

    /**
     * Hardware index of the color
     */
    unsigned char hardwareIndex;

    /**
     * Is the color used?
     */
    unsigned char used;

    /**
     * Number of occurrencies of this color
     */
    int count;

} RGBi;

/**
 * @brief Graphic resource structure
 *
 * The data structure stores metadata and access methods for graphic resources in C 
 * during the compilation and drawing-code generation phases of ugBASIC. It tracks 
 * where the data resides, how it is formatted, and how the instructions to render 
 * it should be issued.
 */
typedef struct _Resource {

    /**
     * Identifies the actual symbol or variable containing the graphic 
     * data (or its corresponding pointer/address) to be used in drawing routines.
     */
    char        *   realName;

    /**
     * Indicates the memory bank where the resource is located when it does not 
     * reside in the always-accessible (resident) memory; this allows for memory 
     * paging or bank selection prior to access.
     */
    int             bankNumber;

    /**
     * Distinguishes whether `realName` represents the graphic data directly or an 
     * address (pointer) that references such data. 
     */
    int             isAddress;

    /**
     * Indicates whether the graphical data is stored in a compressed format, 
     * thus requiring a decompression routine either before or during use.
     */
    int             compression;

    /**
     * Indicates whether the graphical resource has been transformed/rendered into 
     * sequences of instructions or executable code, rather than remaining as a 
     * simple table of raw data.
     */
    int             isCompiled;

    /**
     * Specifies the category of the resource to be drawn (such as `IMAGE`, `ATLAS`, 
     * `SEQUENCE`, or other supported types), guiding the selection of the appropriate 
     * rendering routine.
     */
    VariableType    type;

} Resource;

/**
 * @brief Structure to track memory area
 *
 * This structure describes a single memory zone that can be used by ugBASIC within a 
 * linked list. It tracks the zone's identifier, its address boundaries, the current 
 * allocation/write position, its total size, and its access mode (`MemoryAreaType`).
*/
typedef struct _MemoryArea {

    /**
     * Uniquely distinguishes each memory zone registered by the compiler or memory manager.
     */
    int id;

    /**
     * Marks the first address of the range assigned to the memory zone.
     */
    int start;

    /**
     * Tracks the position reached during data allocation or placement within the area; this 
     * allows for the calculation of remaining space and the next available address.
     */
    int current;

    /**
     * Defines the upper usable limit of the zone; this is used to verify that `current` 
     * (along with the footprint of any new data) does not exceed the area's capacity. 
     */
    int end;

    /**
     * Indicates the available size of the memory zone (consistent with the range between 
     * `start` and `end`).
     */
    int size;

    /**
     * Specifies the behavior of the zone according to `MemoryAreaType` (`DIRECT`, `GATED`, 
     * or `RAM`), guiding preliminary access operations and loading/initialization 
     * procedures.
     */
    MemoryAreaType type;

    /** 
     * Links the current element to the subsequent `MemoryArea` structure in a linked 
     * list (or is set to `NULL` if it is the final zone). 
     */
    struct _MemoryArea * next;

} MemoryArea;

/**
 * @brief Structure of a single constant
 *
 * This structure describes a single constant defined within an ugBASIC program. 
 * It stores the constant's identifiers, type, import and emission status, any 
 * relative dependency, and its value—represented in various supported formats—within 
 * a linked list.
 */
typedef struct _Constant {

    /**
     * The logical or symbolic name used to refer to the constant within 
     * the ugBASIC source code.
     */
    char * name;

    /** 
     * The actual name or symbol used during code emission (e.g., to avoid 
     * name collisions, apply prefixes, or comply with the conventions of 
     * the assembler/target). 
     */
    char * realName;

    /**
     * Identifies the category of the constant via `ConstantType` (`CT_INTEGER`, 
     * `CT_STRING`, `CT_FLOAT`), which determines which value field is the 
     * primary one.
     */
    ConstantType    type;

    /** 
     * Indicates whether the constant originates from existing sources or 
     * definitions, rather than having been created from scratch. 
     */
    int imported;

    /** 
     * Stores the initial value when the constant is of the integer type (`CT_INTEGER`).
     */
    int value;

    /** 
     * A `StaticString` structure that holds the textual content when the constant 
     * is a string (`CT_STRING`).
     */
    StaticString * valueString;

    /** 
     * Stores the decimal numeric value when the constant is of the floating-point 
     * type (`CT_FLOAT`).
     */
    double valueFloating;

    /**
     * Tracks whether the constant has already been written to the generated output, 
     * preventing duplicate emissions or unnecessary cycles. 
     */
    int emitted;

    /**
     * Contains the name of another constant upon which this constant’s value is based; 
     * this is useful for determining the order of evaluation or resolving relative 
     * expressions. 
     */
    char * relative;

    /** 
     * Links the current element to the next node in the linked list of constants 
     * (`NULL` for the final element). 
     */
    struct _Constant * next;

} Constant;

/**
 * @brief Structure of jumping label
 * 
 * This structure represents a single jump label defined within an ugBASIC program. 
 * It stores both the textual/alphanumeric identifier and the numeric identifier in 
 * a linked list, facilitating the management and resolution of jumps during the 
 * compilation process.
 */
typedef struct _Label {

    /** 
     * Stores the symbolic name of the label when it is defined or referenced via 
     * an alphanumeric identifier (or `NULL` if the label is purely numeric). 
     */
    char * name;

    /** 
     * Stores the numeric value of the label for jumps based on numbers (in the style of 
     * classic BASIC; contains a sentinel or invalid value if the label is strictly 
     * nominal). 
     */
    int number;

    /** 
     * Links the current node to the next one in the linked list of labels (`NULL` for 
     * the final element), enabling the registration, lookup, and verification of all 
     * labels throughout the program. 
     */
    struct _Label * next;

} Label;


/**
 * @brief Configuration of floating data type
 */
typedef struct _FloatType {

    /**
    * Precision
    */
    FloatTypePrecision precision;

    /**
    * Trigonometric angle metric
    */
    FloatTypeAngle angle;

} FloatType;

/**
 * @brief Structure for back tracking the offset calculation
 */
typedef struct _OffsettingVariable {

    /**
     * Is about a sequence?
     */
    int sequence;

    /**
     * Back referenced variable
     */
    struct _Variable * variable;
    
    /** 
     * Link to the next offsetting 
     */
    struct _OffsettingVariable * next;

} OffsettingVariable;

/**
 * @brief Structure for offset calculation
 */
typedef struct _Offsetting {

    /**
     * Size of an single element
     */
    int size;

    /**
     * Count of elements
     */
    int count;

    /**
     * Back referenced variable
     */
    OffsettingVariable * variables;

    /** 
     * Link to the next offsetting 
     */
    struct _Offsetting * next;

} Offsetting;

/**
 * @brief Structure of a generic decoded image
 *
 * This structure represents a generic image decoded from one of the formats 
 * supported by ugBASIC. It encapsulates the bitmap data, geometric dimensions, 
 * depth (in bytes per pixel), size in memory and on disk, the associated palette, 
 * and a pointer to the next image in a linked list.
 */
typedef struct _ImageDescriptor {

    /**
     * Points to the buffer containing the image's decoded pixels, ready for conversion, 
     * optimization, or output for the ugBASIC target hardware. 
     */
    char *                      data;

    /**
     * Indicates the image width in pixels. 
     */
    int                         width;

    /**
     * Indicates the image height in pixels. 
     */
    int                         height;

    /**
     * Specifies how many bytes each individual pixel occupies within the 
     * decoded representation (`data`). 
     */
    int                         depth;

    /**
     * Indicates the memory footprint (in bytes) of the decoded image data. 
     */ 
    int                         size;

    /**
     * Stores the size in bytes of the original source file on disk, either 
     * before or during decoding. 
     */
    int                         fileSize;

    /**
     * Points to the color table or structure associated with the image 
     * (particularly useful for indexed images or those adapted to the 
     * target hardware's palettes). 
     */
    RGBi                    *   colors;

    /**
     * Indicates how many color entries are present in `colors`. 
     */
    int                         colorsCount;

    /**
     * Links the current descriptor to the next one in a linked list (`NULL`
     * for the final element), allowing for the handling of multiple images 
     * decoded in sequence. 
     */
    struct _ImageDescriptor *   next;

} ImageDescriptor;

/**
 * @brief Structure of a generic decoded sprite sheet
 * 
 * The structure describes a generic sprite sheet (an atlas of frames) decoded from 
 * one of the formats supported in ugBASIC. It links the source image (`ImageDescriptor`)
 * to grid-based cropping parameters and a list of the individual extracted frames.
 */
typedef struct _AtlasDescriptor {

    /**
     * Points to the decoded `ImageDescriptor` from which the atlas frames are extracted.
     */
    struct _ImageDescriptor *   image;

    /**
     * Define the width of each individual cropped frame. 
     */
    int                         frameWidth;

    /**
     * Define the height (in pixels) of each individual cropped frame. 
     */
    int                         frameHeight;

    /**
     * These indicate the starting horizontal coordinate
     * within the source image from which the extraction process begins 
     * (useful for skipping borders or graphical headers).
     */
    int                         originX;

    /**
     * These indicate the starting vertical coordinate
     * within the source image from which the extraction process begins 
     * (useful for skipping borders or graphical headers).
     */
    int                         originY;

    /**
     * These represent the horizontal displacement applied at 
     * each step of the cropping process (for example, the distance or interval 
     * between the start of one frame and the next, including any margins or spacing).
     */
    int                         offsetX;

    /**
     * These represent the vertical displacement applied at 
     * each step of the cropping process (for example, the distance or interval 
     * between the start of one frame and the next, including any margins or spacing).
     */
    int                         offsetY;

    /**
     * These indicate the number of columns of frames
     * contained within the atlas.
     */
    int                         horizontal;

    /**
     * These indicate the number of rows of frames,
     * contained within the atlas.
     */
    int                         vertical;

    /**
     * This points to the collection (typically a linked list, connected via 
     * the `next` field of `ImageDescriptor`) of the individual frames that 
     * have been extracted.
     */
    struct _ImageDescriptor *   frames;

    /**
     * This tracks the total number of individual frames actually generated 
     * and populated within the `frames` collection.
     */
    int                         count;

} AtlasDescriptor;

/**
 * @brief Reference to internal representation of an array
 */
typedef struct _ArrayReference {

    /**
     * Temporary storage for array access
     */
    int arrayIndexes;

    /**
     * Temporary storage for array access
     */
    char * arrayIndexesEach[MAX_ARRAY_DIMENSIONS];

    /**
     * Temporary storage for array access (using constants)
     */
    int arrayIndexesDirectEach[MAX_ARRAY_DIMENSIONS];

} ArrayReference;

/**
 * @brief Structure of a strip
 *
 * This structure defines the traversal order of frames extracted from an 
 * `AtlasDescriptor`, effectively transforming a grid/atlas into a virtual SEQUENCE
 * within ugBASIC. This allows for the reordering, selection, or reuse of frames 
 * without the need to duplicate bitmap data.
 */
typedef struct _Strip {

    /**
     * Uniquely identifies each `Strip` within an atlas or program, allowing the desired 
     * virtual sequence to be referenced or associated.
     */
    int     id;

    /**
     * The single frames per strip.
     */
    int     frames[MAX_FRAMES_PER_STRIP];

    /**
     * Specifies how many frames make up the `Strip`, defining the length of the virtual 
     * sequence and serving as a safe boundary for indexing and loops.
     */
    int     count;

    /**
     * Links the current instance to the next `Strip` structure in a linked list (`NULL` 
     * for the final element), enabling the definition of multiple virtual sequences 
     * (e.g., walking, jumping, attacking) derived from the same atlas. 
     */
    struct _Strip * next;

} Strip;

/**
 * @brief Structure of a single variable
 *
 * This structure contains all the information required to manage a variable 
 * within ugBASIC. It therefore includes both the strictly necessary information 
 * and related data.
 */
typedef struct _Variable {

    /** 
     * Name of the variable (in the program) 
     */
    char * name;

    /** 
     * Real name (used for source generation) 
     */
    char * realName;

    /** 
     * Only for temporary vars: the meaning for this variable 
     */
    char * meaningName;

    /** 
     * Variable type 
     */
    VariableType type;

    /** 
     * Precision type (if float) 
     */
    FloatTypePrecision precision;

    /** 
     * This flag mark if this variable is temporary or not 
     */
    int temporary;

    /** 
     * This flag mark if this variable is used (1) or not (0); 
     * it is valid only for temporary one. 
     */
    int used;

    /** 
     * This flag mark if this variable is locked (1) or not (0); 
     * it is valid only for temporary one and avoid to free
     * variables that are still used. 
     */
    int locked;

    /** 
     * This flag mark if this variable is imported by external ASM
     */
    int imported;

    /** 
     * This flag mark if this variable has been assigned.
     * If it is temporary MUST not be outputed as value.
     */
    int assigned;

    /** 
     * The last value of the variable, as given by last assignment.
     */
    int value;

    /** 
     * The first assigned value of the variable, as given by last (re)definition.
     */
    int initialValue;

    /** 
     * If this variable has been initialized by a numeric value,
     * this flag will be setted.
     */
    int initializedByConstant;

    /** 
     * The pointer to the constant string.
     */
    StaticString * valueString;

    /** 
     * The static floating's value, as given by last (re)definition.
     */
    double valueFloating;

    /**
     * Position of the bit inside the byte.
     */
    int bitPosition;

    /**
     * Position of the byte inside the (generic) bitstream.
     */
    int bitByte;

    /** 
     * The static buffer's value, as given by last (re)definition.
     */
    unsigned char * valueBuffer;

    /** 
     * Original coordinate variable referred to this one
     * when ORIGIN is in effect.
     */
    struct _Variable * origin;

    /** 
     * Reflected variable.
     */
    unsigned char * reflected;

    /** 
     * The size of the (naive/compressed) static buffer (in bytes).
     */
    int size;

    /** 
     * The size of the (uncompressed) static buffer (in bytes).
     */
    int uncompressedSize;

    /** 
     * The type of compressor.
     */
    Compression compression;

    /** 
     * The absolute address of this variable (if any).
     */
    int absoluteAddress;

    /** 
     * Is a printable buffer?
     */
    int printable;

    /** 
     * Pointer to the bank where this variable belongs to.
     */
    Bank * bank;

    /** 
     * Pointer to the memory area where this variable belongs to.
     */
    MemoryArea * memoryArea;

    /** 
     * If the variable is an ARRAY,
     * this is the number of dimensions.
     */
    int arrayDimensions;

    /** 
     * If the variable is an ARRAY,
     * this is the size of each dimension.
     */
    int arrayDimensionsEach[MAX_ARRAY_DIMENSIONS];

    /** 
     * If the variable is an ARRAY,
     * this is the values to be used to initialize it.
     */
    Constant * arrayInitialization;

    /** 
     * If the variable is an ARRAY,
     * this is the relative variable type.
     */
    VariableType arrayType;

    /** 
     * If the variable is an ARRAY of FLOAT,
     * this is the relative precision.
     */
    FloatTypePrecision arrayPrecision;

    /** 
     * ???
     */
    int threaded;

    /** 
     * If the variable is an ATLAS or SEQUENCE,
     * this is the size of the frame.
     */
    int frameSize;

    /** 
     * If the variable is an ATLAS or SEQUENCE,
     * this is the count of frames.
     */
    int frameCount;

    /** 
     * Is statically initialized?
     */
    int staticalInit;

    /** 
     * If the variable is an IMAGE, ATLAS or SEQUENCE,
     * this is the original data of the bitmap. 
     */
    char * originalBitmap;

    /** 
     * If the variable is an IMAGE, ATLAS or SEQUENCE,
     * this is the original width of the bitmap. 
     */
    int originalWidth;

    /** 
     * If the variable is an IMAGE, ATLAS or SEQUENCE,
     * this is the original height of the bitmap. 
     */
    int originalHeight;

    /** 
     * If the variable is an IMAGE, ATLAS or SEQUENCE,
     * this is the original depth of the bitmap. 
     */
    int originalDepth;

    /** 
     * If the variable is an IMAGE, ATLAS or SEQUENCE,
     * this is the original number of colors of the bitmap. 
     */
    int originalColors;

    /**
     * If the variable is a TILEMAP, this is the width of the map.
     */
    int mapWidth;

    /**
     * If the variable is a TILEMAP, this is the height of the map.
     */
    int mapHeight;

    /**
     * If the variable is a TILEMAP, this is the number of layers.
     */
    int mapLayers;

    /**
     * If the variable is an ATLAS / SEQUENCE, this is the width of the frame.
     */
    int frameWidth;

    /**
     * If the variable is an ATLAS / SEQUENCE, this is the height of the frame.
     */
    int frameHeight;

    /**
     * If variable is an TILEMAP, this is the first GID.
     */
    int firstGid;
    
    /** 
     * Original bitmap palette (if IMAGE/ATLAS/SEQUENCE).
     */
    RGBi originalPalette[MAX_PALETTE];

    /** 
     * Bank to be used to store the content of this variable.
     */
    int bankAssigned;

    /** 
     * Resident shared assigned to this variable.
     */
    int residentAssigned;

    /** 
     * Unique ID assigned to this variable (if banked).
     */
    int variableUniqueId;

    /** 
     * Is this variable object of a BANK READ / BANK WRITE? 
     */
    int bankReadOrWrite;
    
    /** 
     * If ATLAS, this is the original tsx' tileset attached (if used) 
     */
    TsxTileset * originalTileset;

    /** 
     * If the variable is of type TILEMAP, this is the tileset (ATLAS).
     */
    struct _Variable * tileset;

    /** 
     * If the variable is of type TILEMAP, this is the original 
     * tmx's tileset attached (if used).
     */
    TmxMap * originalTilemap;

    /** 
     * This flag mark if this variable is read only (1) or not (0); 
     * read only variables could be stored into non writable memory.
     */
    int readonly;

    /**
     * This flag mark if a variable must be seen as a "memory placeholder"
     * for a data stored into the mass storage.
     */
    int onStorage;

    /**
     * Linked offsetting for each frame
     */
    Offsetting * offsettingFrames;

    /**
     * Linked offsetting for each sequence
     */
    Offsetting * offsettingSequences;

    /**
     * If this variable is a MUSIC, this is the reference of
     * any SID file that could be loaded into.
     */
    SIDFILE * sidFile;

    /**
     * If this variable is an ATLAS, this is the reference
     * of the first Strip, in order to make a virtual SEQUENCE.
     */
    Strip   *   strips;

    /**
     * If this variable is a COMPILED IMAGE, ATLAS or SEQUENCE,
     * this is the number of compiled frames.
     */
    int memoryOffsetCount;

    /**
     * If this variable is a COMPILED IMAGE, ATLAS or SEQUENCE,
     * this array will contain the offset for each (compiled) frame.
     */
    int memoryOffset[ 256 ];

    /**
     * If this variable is of type SAMPLES, this is the
     * original sampling frequency.
     */
    int frequency;

    /**
     * Has this image been used by any PUT IMAGE
     * o similar instructions?
     */
    int usedImage;

    /**
     * If this variable is an IMAGE, ATLAS or SEQUENCE,
     * this is the offset for the color component of the
     * image, in terms of native format image.
     */
    int offsetColor;

    /**
     * If this variable if of type TYPE, this is the
     * reference to the TYPE definition.
     */
    struct _Type * typeType;

    /** 
     * Link to the next variable (NULL if this is the last one).
     */
    struct _Variable * next;

} Variable;

/**
 * @brief Structure of a single field for user defined type
 *
 * This structure represents an individual field belonging to a user-defined 
 * composite type (`TYPE`) in ugBASIC. It stores the field's symbolic name, 
 * its associated type, its offset from the beginning of the structure, and a 
 * `next` pointer linking it to the subsequent field in a linked list.
 */
typedef struct _Field {

    /**
     * Stores the textual identifier of the field as declared in the ugBASIC `TYPE`. 
     * It is used for reference resolution (e.g., `instance.field`) and for uniqueness 
     * checks within the definition.
     */
    char * name;

    /**
     * Indicates the type of the field (such as `VT_*` codes for scalar/elementary types, 
     * or a reference to another type), which allows for the determination of size, 
     * signedness, and compatibility within expressions.
     */
    VariableType type;

    /**
     * Represents the distance (in bytes or addressing units) from the start of the 
     * `TYPE` structure to the field's position; this is essential for calculating 
     * actual memory addresses during read or write operations.
     */
    int offset;

    /**
     * Connects the current field descriptor to the next field in the linked list 
     * (set to `NULL` for the final field), enabling the entire `TYPE` definition 
     * to be traversed in order.
     */
    struct _Field * next;

} Field;

/**
 * @brief Structure of a user defined type
 *
 * This structure describes a user-defined data structure (`TYPE`) in ugBASIC. It 
 * stores the type's name, its total size, a pointer to the first field (`Field`) 
 * in a singly linked list, and a link (`next`) to the subsequent `TYPE` definition 
 * within the list of user-defined types.
 */
typedef struct _Type {

    /**
     * Stores the symbolic name assigned to the `TYPE` within an ugBASIC program; this 
     * is used to identify the type during declarations, variable usage, access to 
     * nested fields, and semantic checks.
     */
    char * name;

    /**
     * Indicates the total footprint (in bytes or addressing units) occupied by an 
     * instance of the `TYPE`. This is required for allocating memory—or space within 
     * a specific area/bank—and for calculating offsets or array strides.
     */
    int size;

    /**
     * Points to the head of the singly linked list of `Field` structures that compose 
     * the `TYPE`, allowing for iteration through all fields via `field->next`.
     */
    struct _Field * first;

    /**
     * Links the current definition to the next `Type` structure in the list of 
     * user-defined types (set to `NULL` for the final element).
     */
    struct _Type * next;

} Type;

/**
 * @brief Structure of a `PROCEDURE`
 */
typedef struct _Procedure {

    /** 
     * Name of the procedure (in the program). 
     */
    char * name;

    /** 
     * Name of the procedure (in the assembly source).
     */
    char * realName;

    /**
     * Number of parameters for this procedure.
     */
    int parameters;

    /**
     * Name of each static variables used as parameters.
     */
    char * parametersEach[MAX_PARAMETERS];

    /**
     * If this is a SYSTEM PROCEDURE,
     * this is the register / stack to use.
     */
    int parametersAsmioEach[MAX_PARAMETERS];

    /**
     * Value of each parameter, if called using direct value.
     */
    int parametersValueEach[MAX_PARAMETERS];

    /**
     * Type of each static variables used as parameters.
     */
    VariableType parametersTypeEach[MAX_PARAMETERS];

    /**
     * Is a protothread?
     */
    int protothread;

    /**
     * Is declared?
     */
    int declared;

    /**
     * Is a system procedure?
     */
    int system;

    /**
     * Absolute address of the procedure.
     */
    int address;

    /**
     * Temporary storage for (cpu) return definition.
     */
    int returns;
    
    /**
     * Temporary storage for (cpu) return.
     */
    char * returnsEach[MAX_PARAMETERS];

    /**
     * Temporary storage for (cpu) asmio return.
     */
    int returnsAsmioEach[MAX_PARAMETERS];

    /**
     * Temporary storage for (cpu) asmio definition.
     */
    VariableType returnsTypeEach[MAX_PARAMETERS];

    /** 
     * Link to the next procedure (NULL if this is the last one).
     */
    struct _Procedure * next;

} Procedure;

/**
 * @brief Structure of a single conditional jump.
 */
typedef struct _Conditional {

    /** 
     * Type of conditional.
     */
    ConditionalType type;

    /** 
     * Label to jump. 
     */
    char *label;

    /** 
     * Expression to evaluate. 
     */
    Variable *expression;

    /** 
     * Incremental index for forced jumps. 
     */
    int index;

    /** 
     * In case of SELECT...CASE, case else has been emitted?
     */
    int caseElse;

    /** 
     * Link to the next conditional. 
     */
    struct _Conditional * next;

} Conditional;

/**
 * @brief Structure of a single loop.
 */
typedef struct _Loop {

    /** 
     * Type of loop.
     */
    LoopType type;

    /** 
     * Label to jump. 
     */
    char *label;

    /** 
     * If loop is FOR...NEXT,
     * variable with index. 
     */
    Variable *index;

    /** 
     * If loop is FOR...NEXT,
     * variable with from. 
     */
    Variable *from;

    /** 
     * If loop is FOR...NEXT,
     * variable with from (resident). 
     */
    Variable *fromResident;

    /** 
     * If loop is FOR...NEXT,
     * variable with to.
     */
    Variable *to;

    /** 
     * If loop is FOR...NEXT,
     * variable with to (resident).
     */
    Variable *toResident;

    /** 
     * If loop is FOR...NEXT,
     * variable with step.
     */
    Variable *step;

    /** 
     * If loop is FOR...NEXT,
     * variable with step (resident).
     */
    Variable *stepResident;

    /** 
     * If loop is FOR...NEXT,
     * variable with zero value.
     */
    Variable *zero;

    /** 
     * Is a simple FOR...NEXT?
     */
    int statical;
    
    /** 
     * Next loop.
     */
    struct _Loop * next;

} Loop;

/**
 * @brief Structure of a single pattern.
 */
typedef struct _Pattern {

    /**
     * Pattern to match (with wildcards).
     */
    char * pattern;

    /** 
     * Next pattern.
     */
    struct _Pattern * next;

} Pattern;

/**
 * @brief Structure of a single loaded file
 */
typedef struct _LoadedFile {

    /**
     * File name of the loaded file.
     */
    char * fileName;

    /**
     * Variabled used to load the file.
     */
    Variable * variable;

    /** 
     * Next loaded file.
     */
    struct _LoadedFile * next;

} LoadedFile;

/**
 * @brief Structure of a single screen mode
 */
typedef struct _ScreenMode {

    /**
     * Unique identification for the mode.
     */
    int         id;

    /**
     * Description of the screen mode.
     */
    char *      description;

    /**
     * Is it a bitmap mode?
     */
    int         bitmap;

    /**
     * Screen width (in pixel if bitmap, characters if not).
     */
    int         width;

    /**
     * Screen height (in pixel if bitmap, characters if not).
     */
    int         height;

    /**
     * Screen colors.
     */
    int         colors;

    /**
     * Width of a single character on this screen main.
     */
    int         tileWidth;

    /**
     * Height of a single character on this screen main.
     */
    int         tileHeight;

    /**
     * Calculated score for automatic screen mode selection.
     */
    int         score;

    /**
     * Is this mode selected?
     */
    int         selected;

    /**
     * Link to the next screenmode.
     */
    struct _ScreenMode  * next;

} ScreenMode;

/**
 * @brief Configuration of dynamic string engine
 */
typedef struct _DString {

    /**
     * Maximum number of simultaneous dynamic strings.
     */
    int count;

    /**
     * Maximum space occupied by dynamic strings.
     */
    int space;

} DString;

/**
 * @brief Configuration of protothreading (multithreading)
 */
typedef struct _ProtothreadConfig {

    /**
     * Maximum number of simultaneous threads.
     */
    int count;

} ProtothreadConfig;

/**
 * @brief Configuration of keyboard
 */
typedef struct _KeyboardConfig {

    /**
     * Character expected and treated as a separator when requesting multiple values 
     * ​​using the <b>INPUT</b> command.
     */
    char separator;

    /**
     * Keyboard buffer size.
     */
    int size;

    /**
     * Character used as a cursor.
     */
    char cursor;

    /**
     * Rate of repetition (in terms of ticks).
     */
    char rate;

    /**
     * Latency on repetition (in terms of ticks).
     */
    char latency;

    /**
     * Release time (in terms of ticks).
     */
    char release;

    /**
     * Delay time (in terms of ticks).
     */
    char delay;

    /**
     * Is keyboard reading sync?
     */
    char sync;

} KeyboardConfig;

/**
 * @brief Configuration of joystick
 */
typedef struct _JoystickConfig {

    /**
     * Number of retries in reading.
     */
    int retries;

    /**
     * Must we use the TSB encoding of directions?
     */
    int values;

    /**
     * Is joystick reading sync?
     */
    int sync;

    /**
     * Is joystick not emulated?
     */
    int notEmulated;

} JoystickConfig;

/**
 * @brief Configuration of specific behaviours
 */
typedef struct _VestigialConfig {

    /**
     * Is screen mode unique over all the BASIC program?
     */
    char screenModeUnique;

    /**
     * Is double buffer selected?
     */
    char doubleBufferSelected;
    /**
     * Is double buffer active?
     */
    char doubleBuffer;

    /**
     * Is the color palette preserved?
     */
    char palettePreserve;

    /**
     * Is CLS called implictly at startup?
     */
    char clsImplicit;

    /**
     * Is allowed to call BIOS routines, instead of internal one?
     */
    char biosAllowed;
    
    /*  */

    /**
     * RETROCOMPATIBLE HACK
     * Are we compiling "ACME" game with ugBASIC >= 1.17.2 ?
     */    
    char rchack_acme_1172;

    /**
     * RETROCOMPATIBLE HACK
     * Are we compiling "5 Tides at the Purple Oyster Beach" game with ugBASIC >= 1.17.2 ?
     */    
    char rchack_ostra_1172;

    /**
     * RETROCOMPATIBLE HACK
     * Are we compiling "Beyond the Door" game with ugBASIC >= 1.17.1 ?
     */        
    char rchack_btd_1171;

    /**
     * RETROCOMPATIBLE HACK
     * Are we compiling "Cocon" game with ugBASIC >= 1.16.3 ?
     */        
    char rchack_cocon_1163;

    /**
     * RETROCOMPATIBLE HACK
     * Are we compiling "Pick the star" game with ugBASIC >= 1.16.3 ?
     */        
    char rchack_pick_the_star_1163;

    /**
     * RETROCOMPATIBLE HACK
     * Are we compiling "4 gravity" game with ugBASIC >= 1.16.3 ?
     */        
    char rchack_4gravity_1163; // up to 1.16.3

    /**
     * RETROCOMPATIBLE HACK
     * Are we compiling "4 gravity" game with ugBASIC >= 1.16.4 ?
     */        
    char rchack_4gravity_1164; // up to 1.16.4

    /**
     * RETROCOMPATIBLE HACK
     * Are we compiling "4 gravity" game with ugBASIC >= 1.18.1 ?
     */        
    char rchack_4gravity_1181; // up to 1.18.1

    /**
     * RETROCOMPATIBLE HACK
     * Are we compiling "falling balls" game with ugBASIC >= 1.16.3 ?
     */        
    char rchack_falling_balls_1163;

    /**
     * RETROCOMPATIBLE HACK
     * Are we compiling "Creepy Carrots" game with ugBASIC >= 1.16.3 ?
     */            
    char rchack_ccarrots_1163;

    /**
     * RETROCOMPATIBLE HACK
     * Are we compiling "Creepy Carrots" game with ugBASIC >= 1.18.1 ?
     */            
    char rchack_ccarrots_1181;

    /**
     * RETROCOMPATIBLE HACK
     * Are we compiling "Hangword" game with ugBASIC >= 1.18.1 ?
     */            
    char rchack_hangword_1181;

    /**
     * RETROCOMPATIBLE HACK
     * Are we compiling "Lader" game with ugBASIC >= 1.18.2 ?
     */            
    char rchack_lader_1182;

    /**
     * RETROCOMPATIBLE HACK
     * Are we compiling "Open Pilantra" demo with ugBASIC >= 1.18.2 ?
     */
    char rchack_opil_1182;

} VestigialConfig;

/**
 * @brief Configuration of font management
 */
typedef struct _FontConfig {

    /**
     * Font to be used.
     */
    FontSchema schema;

    /**
     * Is the font data optimized?
     */
    int optimized;

} FontConfig;

/**
 * @brief Configuration of multiplexing sprites
 */
typedef struct _MultiplexingSpriteConfig {

    /**
     * Is position updates asynchronous?
     */
    int                 async;

} MultiplexingSpriteConfig;

/**
 * @brief Configuration of audio output
 */
typedef struct _AudioConfig {

    /**
     * Is sound generated asynchronously?
     */
    int                 async;

    /**
     * Target of audio generation.
     */
    AudioDeviceName     target;

} AudioConfig;

/**
 * @brief Structure to store local optimizations
 */
typedef struct _CpuOptimization {

    /**
     * Track which optimized versions of the routine for calculating the 
     * product by multiples of two have been generated (8 bit version).
     */
    int cpu_math_mul2_const_8bit_generated[8];

    /**
     * Track which optimized versions of the routine for calculating the 
     * product by multiples of two have been generated (16 bit version).
     */
    int cpu_math_mul2_const_16bit_generated[16];

    /**
     * Track which optimized versions of the routine for calculating the 
     * product have been generated (n bit version).
     */
    int cpu_math_mul_nbit_to_nbit[32];

    /**
     * Track which optimized versions of the routine for calculating the 
     * division have been generated (n bit version).
     */
    int cpu_math_div_nbit_to_nbit[32];

    /**
     * Track which optimized versions of the routine for calculating the 
     * division with a constant have been generated (n bit version).
     */
    int cpu_math_div_nbit_to_nbit_const[32];

} CpuOptimization;

/**
 * @brief Structure to store bank access optimizations
 */
typedef struct _BankAccessOptimization {

    /**
     * Has the routine to retrieve 1 byte from a memory bank been generated?
     */
    int read1;

    /**
     * Has the routine to retrieve 2 bytes from a memory bank been generated?
     */
    int read2;

    /**
     * Has the routine to retrieve 4 bytes from a memory bank been generated?
     */
    int read4;

    /**
     * Has the routine to retrieve N bytes from a memory bank been generated?
     */
    int readn;

    /**
     * Has the routine to store 1 byte to a memory bank been generated?
     */
    int write1;

    /**
     * Has the routine to store 2 bytes to a memory bank been generated?
     */
    int write2;

    /**
     * Has the routine to store 4 bytes to a memory bank been generated?
     */
    int write4;

    /**
     * Has the routine to store N bytes to a memory bank been generated?
     */
    int writen;

} BankAccessOptimization;

/**
 * @brief Structure to store macro definitions for embedded language
 */
typedef struct _Macro {

    /**
     * Name of the macro.
     */
    char * name;

    /**
     * Name of parameters.
     */
    char * parameters[MAX_TEMPORARY_STORAGE];

    /**
     * Count of parameters.
     */
    int parameterCount;

    /**
     * Content of the macro.
     */
    char * lines[MAX_TEMPORARY_STORAGE];

    /**
     * Number of lines of the content macro.
     */
    int lineCount;

    /**
     * Link to the next macro.
     */
    struct _Macro * next;
    
} Macro;

/**
 * @brief Structure to store result of execution of embedded language
 */
typedef struct _EmbedResult {

    /**
     * Line examinated.
     */
    char * line;

    /**
     * Current line number.
     */
    int current;

    /**
     * Is this code excluded?
     */
    int excluded[MAX_NESTED_ARRAYS];

    /**
     * Is under condition?
     */
    int conditional;

    /**
     * List of defined macros.
     */
    Macro * macro;

    /**
     * Current macro under definition.
     */
    Macro * currentMacro;

    /**
     * Values (for macro calling).
     */
    char * values[MAX_TEMPORARY_STORAGE];

    /**
     * Number of values (for macro calling).
     */
    int valueCount;

    /**
     * Lines of code (for macro)
     */
    char * lines[MAX_TEMPORARY_STORAGE];

    /**
     * Numer of lines (for macro calling)
     */
    int lineCount;

} EmbedResult;

/**
 * @brief Descriptor of a single tile.
 */
typedef struct _TileDescriptor {

    /**
     * Magnitude of white area(s).
     */
    int whiteArea;

    /**
     * Number of horizontal edges (for each row)
     */
    int horizontalEdges[8];

    /**
     * Number of vertical edges (for each column)
     */
    int verticalEdges[8];

} TileDescriptor;

/**
 * @brief Data of a single tile.
 */
typedef struct _TileData {

    /**
     * Data (8 bytes x 8 pixels)
     */
    char data[8];

} TileData;

/**
 * @brief Descriptors of tiles
 */
typedef struct _TileDescriptors {

    /**
     * Index of the first tile defined.
     */
    int                 first;

    /**
     * Index of the first tile available.
     */
    int                 firstFree;

    /**
     * Index of the last tile available.
     */
    int                 lastFree;

    /**
     * Number of tiles defined.
     */
    int                 count;

    /**
     * Descriptors of tiles.
     */
    TileDescriptor *    descriptor[512];

    /**
     * Data of tiles.
     */
    TileData            data[512];

} TileDescriptors;

/**
 * @brief Structure of a blit definition
 */
typedef struct _Blit {

    /**
     * Name of the BLIT (as seen from BASIC source).
     */
    char * name;

    /**
     * Name of the BLIT (as seen on generated code).
     */
    char * realName;

    /**
     * Actual free registers.
     */
    int freeRegisters;

    /**
     * Actual used memory.
     */
    int usedMemory;

    /**
     * Number of sources.
     */
    int sourceCount;

    /**
     * Sources of blits.
     */
    char * sources[MAX_TEMPORARY_STORAGE];

} Blit;

/**
 * @brief Structure of a single DATA segment
 */
typedef struct _DataDataSegment {
    
    /**
     * Type of variables for this DATA segment.
     */
    VariableType type;

    /**
     * If type = VT_FLOAT, this is the relative precision.
     */
    FloatTypePrecision precision;

    /**
     * Absolute address of this segment (relative calculation).
     */
    int absoluteAddress;

    /**
     * Effective data.
     */
    char * data;

    /**
     * Size of data.
     */
    int size;

    /**
     * Link to the next DATA segment.
     */
    struct _DataDataSegment * next;

} DataDataSegment;

/**
 * @brief Structure of DATA segments collection
 */
typedef struct _DataSegment {
    
    /**
     * Type of variables for this DATA segment collection.
     */
    VariableType type;

    /**
     * Is numeric?
     */
    int isNumeric;

    /**
     * Name of DATA segment (used for RESTORE)
     */
    char * name;

    /**
     * Real name of DATA segment (used on data generation)
     */
    char * realName;

    /**
     * Line number for DATA segment (used for RESTORE)
     */
    int lineNumber;

    /**
     * Absolute address of this segment collection (relative calculation).
     */
    int absoluteAddress;

    /**
     * Pointer to first DATA segment.
     */
    DataDataSegment * data;

    /**
     * Link to the next DATA segment collection.
     */
    struct _DataSegment * next;

} DataSegment;

/**
 * @brief Structure of CONSOLE definition
 */
typedef struct _Console {

    /**
     * Unique ID for this console.
     */
    int id;

    /**
     * Left column of CONSOLE.
     */
    int x1;

    /**
     * Top row of CONSOLE.
     */
    int y1;

    /**
     * Right column of CONSOLE.
     */
    int x2;

    /**
     * Bottom row of CONSOLE.
     */
    int y2;

    /**
     * Width of the CONSOLE.
     */
    int width;

    /**
     * Height of the CONSOLE.
     */
    int height;

} Console;

/**
 * @brief Structure of PROGRAM definition
 */
typedef struct _Program {

    /**
     * Program name.
     */
    char * name;

    /**
     * Starting address of code.
     */
    int startingAddress;

} Program;

/**
 * @brief Structure of a single COPPER instruction
 */
typedef struct _CopperInstruction {

    /**
     * Type of operation.
     */
    CopperOperation operation;

    /**
     * First parameter of instruction (if needed).
     */
    int             param1;

    /**
     * Second parameter of instruction (if needed).
     */
    int             param2;

    /**
     * Link to the next COPPER instruction.
     */
    struct _CopperInstruction * next;

} CopperInstruction;

/**
 * @brief Structure of a COPPER list
 */
typedef struct _CopperList {

    /**
     * Name of the copper list (NULL = default one).
     */
    char * name;

    /**
     * Screen mode to be enabled.
     */
    int mode;

    /**
     * First COPPER list instruction.
     */
    struct _CopperInstruction * first;

    /**
     * Links to the next COPPER list.
     */
    struct _CopperList * next;

} CopperList;

/**
 * @brief Configuration of NUMBER data type
 */
typedef struct _NumberConfig {

    /**
     * Max number of bytes for each variable of NUMBER data type.
     */
    int maxBytes;

    /**
     * Max number of digits to be represented when converted to ASCII.
     */
    int maxDigits;

} NumberConfig;

/**
 * @brief Structure of compilation environment
 * 
 * This structure represents the entire compilation context for an ugBASIC source file 
 * throughout the processes of syntax tree traversal, symbol resolution, resource 
 * management, and code emission. Rather than relying on scattered global variables,
 * the compiler consolidates hundreds of state fields into a single `Environment` 
 * instance, which is then passed as the first parameter to internal functions.
 * Each field reflects the current state at a specific point during analysis or 
 * code generation (visible symbols, constants, labels, variables, user-defined 
 * types, memory areas, graphical resources, active options, counters, or status 
 * flags). Passing an `Environment *` as the first argument 
 * makes it explicit which functions read or modify the compilation state, and 
 * ensures a consistent signature for compiler routines. By encapsulating the 
 * state within an `Environment` instance—rather than using static global 
 * variables—multiple compilations can be performed sequentially with isolated 
 * states. This allows for clean restarts or handling within multiple/reentrant 
 * contexts (such as nested compilations, file inclusions/sub-compilations, or 
 * concurrent tests) without cross-contamination.
 */
typedef struct _Environment {

    /**
     * The name of the ugBASIC source file being compiled
     * (extension: *.bas ).
     */
    char * sourceFileName;

    /**
     * The name of the assembly file generated
     * (extension: *.asm ).
     */
    char * asmFileName;

    /**
     * The name of the executable file generated.
     * (extension: it depends on target and output format ).
     */
    char * exeFileName;

    /**
     * The name of the linker file generated
     * (extension: *.cfg, valid only for 6502 based targets ).
     */
    char * configurationFileName;

    /**
     * The name of the debugger file generated
     * (extension: *.lb2, valid only for 6502 based targets ).
     */
    char * debuggerLabelsFileName;

    /**
     * The name of the listing file generated
     * (extension: *.lst ).
     */
    char * listingFileName;

    /**
     * The name of the profile file generated
     * (extension: *.profile ).
     */
    char * profileFileName;

    /**
     * The name of the executer (for profiling).
     */
    char * executerFileName;

    /**
     * The name of the ugBASIC compiler.
     */
    char * compilerFileName;

    /**
     * The name of Windows' shell (cmd.exe),
     * unused under Linux.
     */
    char * cmdFileName;

    /**
     * The name of the app maker program.
     */
    char * appMakerFileName;

    /**
     * The name of the decb program.
     */
    char * decbFileName;

    /**
     * The name of the dir2atr program.
     */
    char * dir2atrFileName;

    /**
     * The name of the dsktools program.
     */
    char * dsktoolsFileName;

    /**
     * The name of the aslinker program.
     */
    char * asLinkerFileName;

    /**
     * The name of the additional information file generated
     * (extension: *.info ).
     */
    char * additionalInfoFileName;

    /**
     * The name of the aslinker program.
     */
    char * temporaryPath;

    /**
     * 
     */
    int analysis;

    /**
     * Maximum number of cycles for peep hole optimizations (0 = disable)
     */
    int peepholeOptimizationLimit;

    /**
     * Maximum number of cycles for profiling.
     */
    int profileCycles;

    /**
     * Enable the visualization of warnings during compilation.
     */
    int warningsEnabled;

    /**
     * Enable the installation of chain tool.
     */
    int installChainTool;

    /**
     * List of embedded methods
     */
    Embedded embedded;

    /**
     * Stats about usage of embedded methods
     */
    Embedded embeddedStats;

    /**
     * Configuration of float type.
     */
    FloatType floatType;

    /**
     * Configuration of dynamic strings.
     */
    DString dstring;

    /**
     * Configuration of NUMBER data type.
     */
    NumberConfig numberConfig;

    /**
     * Configuration of font.
     */
    FontConfig fontConfig;

    /**
     * Configuration of audio output.
     */
    AudioConfig audioConfig;

    /**
     * Configuration of multiplexed sprites.
     */
    MultiplexingSpriteConfig multiplexingSpriteConfig;

    /**
     * Configuration of protothreading.
     */
    ProtothreadConfig protothreadConfig;

    /**
     * Configuration of keyboard.
     */
    KeyboardConfig keyboardConfig;

    /**
     * Configuration of joytick.
     */
    JoystickConfig joystickConfig;

    /**
     * Configuration of special behaviours.
     */
    VestigialConfig vestigialConfig;

    /**
     * Last result of embedded parser.
     */
    EmbedResult embedResult;

    /**
     * Type of output. 
     */
    OutputFileType outputFileType;

    /*
     * Must variables be explicitly defined?
     */
    int optionExplicit;

    /*
     * Does program end with a return to the operating system?
     */
    int finalReturn;

    /*
     * Has graphical operation to be clipped?
     */
    int optionClip;

    /*
     * Has read operation to be safe?
     */
    int optionReadSafe;

    /**
     * List of blit definitions.
     */
    Blit blit;

    /**
     * Precalculated blit (AND).
     */
    char * blitAND;

    /**
     * Precalculated blit (OR).
     */
    char * blitOR;

    /**
     * Precalculated blit (NOT).
     */
    char * blitNOT;
     
    /**
     * Current line parsed.
     */
    char * parsedLine;

    /**
     * Last unique identification number 
     * (used for temporary variables and labels)
     */
    int uniqueId;

    /**
     * Last unique identification number 
     * (used for image and file resources)
     */
    int uniqueResourceId;

    /**
     * List of available screen modes using the current video chipset.
     */
    ScreenMode * screenModes;

    /**
     * List of defined storages.
     */
    Storage * storage;

    /**
     * Pointer to the current storage
     */
    Storage * currentStorage;

    /**
     * Pointer to the current file storage.
     */
    FileStorage * currentFileStorage;

    /**
     * List of user defined types.
     */
    Type * types;

    /**
     * Pointer to the current user defined type.
     */
    Type * currentType;

    /**
     * List of defined labels.
     */
    Label * labels;

    /**
     * List of referred labels.
     */
    Label * referredLabels;

    /*
     * List of stored labels
     */
    Label * storedLabels;

    /**
     * Is DATA used?
     */
    int dataNeeded;

    /**
     * Is LINE used?
     */
    int lineNeeded;

    /**
     * Is RLE compression enabled?
     */
    int enableRle;
    
    /**
     * Effective address of SPRITE graphical data.
     */
    int mspriteMsbokAddress;

    /**
     * Current SL at compile time.
     */
    int currentSl;
    
    /**
     * List of dataSegments.
     */
    DataSegment * dataSegment;

    /**
     * Is RESTORE with dynamic expression used?
     */
    int restoreDynamic;

    /**
     * Is READ used?
     */
    int readDataUsed;

    /**
     * Last defined label (if alphabetical)
     */
    char * lastDefinedLabel;

    /**
     * Last defined label (if numeric)
     */
    int lastDefinedLabelNumeric;

    /**
     * Is last label numeric?
     */
    int lastDefinedLabelIsNumeric;

    /**
     * List of temporary (and not reusable) variables.
     */
    Variable * tempResidentVariables;

    /**
     * Current procedure (for temporary variables),
     * 0 = main program
     */
    int currentProcedure;
    
    /**
     * List of temporary (and reusable) variables (per procedure).
     */
    Variable * tempVariables[MAX_PROCEDURES];

    /**
     * List of constants defined in the program.
     */
    Constant * constants;

    /**
     * List of (global) variables defined in the program.
     */
    Variable * variables;

    /**
     * List of procedures defined in the program.
     */
    Procedure * procedures;

    /**
     * List of (local) variables, defined in the procedure.
     */
    Variable * procedureVariables;

    /**
     * List of patterns for GLOBAL / SHARED variables
     */
    Pattern * globalVariablePatterns;

    /**
     * List of loaded files
     */
    LoadedFile * loadedFiles;

    /**
     * List of strings
     */
    StaticString * strings;

    /**
     * Has a BEGIN GAME LOOP...END GAME LOOP instruction ?
     */
    int hasGameLoop;

    /**
     * Has a RUN PARALLEL instruction?
     */
    int runParallel;

    /**
     * Has a CGOTO instruction?
     */
    int hasCGoto;

    /**
     * Does the program need a BITMASK/BITMASKN temporary variable?
     */
    int bitmaskNeeded;

    /**
     * List of (currently opened) conditionals.
     */
    Conditional * conditionals;

    /**
     * List of (currently opened) loops.
     */
    Loop * loops;

    /**
     * Memory areas available for the specific platform
     */
    MemoryArea * memoryAreas;

   /**
    * Disable direct assignment to memory area.
    */
    int disableMemoryAreas;
    
    /**
     * Current graphical mode
     */
    int currentMode;

    /**
     * Current bitwidth for current mode
     */
    int currentModeBW;

    /**
     * Current tile / bitmap mode
     */
    int currentTileMode;

    /**
     * Current RGB converter
     */
    RgbConverterFunction currentRgbConverterFunction;

    /**
     * Has ugBASIC to check boundaries?
     */
    int checkBoundary;
    
    /**
     * Temporary storage for array definition
     */
    int arrayDimensions;

    /**
     * Temporary storage for array definition
     */
    int arrayDimensionsEach[MAX_ARRAY_DIMENSIONS];

    /**
     * Actual index of nested array access
     */
    int arrayNestedIndex;

    /**
     * Temporary storage for array access
     */
    int arrayIndexes[MAX_NESTED_ARRAYS];

    /**
     * Temporary storage for array access
     */
    char * arrayIndexesEach[MAX_NESTED_ARRAYS][MAX_ARRAY_DIMENSIONS];

    /**
     * Temporary storage for array access (using constants)
     */
    int arrayIndexesDirectEach[MAX_NESTED_ARRAYS][MAX_ARRAY_DIMENSIONS];

    /**
     * Temporary storage for current array
     */
    Variable * currentArray;

    /**
     * Temporary storage for current sprite
     */
    char * currentSprite;

    /**
     * Temporary storage for current sprite number
     */
    int currentSpriteNumber;

    /**
     * Temporary storage for lower limit
     */
    char * lowerLimit;

    /**
     * Temporary storage for upper limit
     */
    char * upperLimit;

    /**
     * Has ugBASIC to CLAMP boundaries when using ADD with limits?
     */
    int clamp;

    /**
     * Current procedure
     */
    char * procedureName;

    /**
     * Temporary storage for address
     */
    int address;

    /**
     * Temporary storage for parameters definition
     */
    int parameters;

    /**
     * Temporary storage for parameters definition
     */
    char * parametersEach[MAX_PARAMETERS];

    /**
     * Temporary storage for (cpu) asmio
     */
    int parametersAsmioEach[MAX_PARAMETERS];

    /**
     * Temporary storage for parameters definition
     */
    VariableType parametersTypeEach[MAX_PARAMETERS];

    /**
     * Temporary storage for (cpu) direct value
     */
    int parametersValueEach[MAX_PARAMETERS];

    /**
     * Temporary storage for (cpu) return definition
     */
    int returns;

    /**
     * Temporary storage for (cpu) return
     */
    char * returnsEach[MAX_PARAMETERS];

    /**
     * Temporary storage for (cpu) asmio return
     */
    int returnsAsmioEach[MAX_PARAMETERS];

    /**
     * Temporary storage for (cpu) asmio definition
     */
    VariableType returnsTypeEach[MAX_PARAMETERS];

    /**
     * Is the current procedure PARALLEL?
     */
    int protothread;

    /**
     * Has the program at least one parallel procedure?
     */
    int anyProtothread;

    /**
     * Reached protothread yield step for current PARALLEL procedure.
     */
    int protothreadStep;
    
    /**
     * Is protothreading forbidden?
     */
    int protothreadForbid;

    /**
     * Current data type for DATA element.
     */
    VariableType dataDataType;

    /**
     * Screen width in pixels (statically determined)
     */
    int screenWidth;

    /**
     * Screen height in pixels (statically determined)
     */
    int screenHeight;

    /**
     * Screen shades (statically determined)
     */
    int screenShades;

    /**
     * Screen colors (statically determined)
     */
    int screenColors;

    /**
     * Number of tiles accessible.
     */
    int screenTiles;

    /**
     * Screen width in characters (statically determined)
     */
    int screenTilesWidth;

    /**
     * Screen height in characters (statically determined)
     */
    int screenTilesHeight;

    /**
     * Console width in characters (statically determined)
     */
    int consoleTilesWidth;

    /**
     * Console height in characters (statically determined)
     */
    int consoleTilesHeight;

    /**
     * Font width in pixels (statically determined)
     */
    int fontWidth;

    /**
     * Font height in pixels (statically determined)
     */
    int fontHeight;

    /*
     * Active console.
     */
    Console activeConsole;

    /*
     * Set of consoles.
     * Additional for internal usage of ugBASIC
     */
    Console consoles[MAX_CONSOLES];

    /**
     * Deployed modules.
     */
    Deployed deployed;

    /**
     * Are stats for embedded modules enabled?
     */

    int embeddedStatsEnabled;

    /**
     * Is the PROCEDURE empty, i.e. not for current target?
     */
    int emptyProcedure;

    /**
     * List of offset table to generate.
     */
    Offsetting * offsetting;

    /**
     * Current descriptors for tiles.
     */
    TileDescriptors * descriptors;

    /**
     * Actual number of tilesets defined
     */
    int tilesetCount;

    /**
     * Data of each tileset
     */
    TileDescriptors * tilesets[MAX_TILESETS];

    /**
     * Is BANKED LOAD by default?
     */
    int bankedLoadDefault;
    
    /**
     * Default type for variables.
     */
    VariableType defaultVariableType;

    /**
     * Is CALL considered as GOTO?
     */
    int optionCallAsGoto;

    /**
     * Is EXEC considered as GOSUB?
     */
    int optionExecAsGosub;

    /**
     * Is CENTER followed by a new line?
     */
    int centerWithoutNewLine;
    
    /**
     * Is color implicit scheme enabled?
     */
    int colorImplicit;

    /**
     * On video chipset with multiple, alternative,
     * palettes, this is the selected palette.
     */
    int paletteSelected;

    /**
     * Current palette index.
     */
    int paletteIndex;

    /**
     * Is the program compiled for 10-liner competition?
     */
    int tenLinerRulesEnforced;

    /**
     * Is running in sandbox?
     */
    int sandbox;

    /**
     * Is double buffering enabled?
     */
    int doubleBufferEnabled;

    /*
     * Gamma correction to be used.
     */
    GammaCorrection gammaCorrection;

    /*
     * List of available expansions memory banks.
     */
    Bank * expansionBanks;

    /*
     * Max size of a single block allocated
     */
    int maxExpansionBankSize[MAX_RESIDENT_SHAREDS];

    /*
     * Number of assembly lines produced until now.
     */
    int producedAssemblyLines;

    /*
     * Number of assembly lines produced until the previous step.
     */
    int previousProducedAssemblyLines;

    /*
     * Current source line analyzed by peephole optimizer.
     */
    int currentSourceLineAnalyzed;

    /*
     * Number of assembly lines removed for currentSourceLine.
     */
    int removedAssemblyLines;

    /*
     * Number of bytes produced for currentSourceLine
     */
    int bytesProduced;

    /*
     * Origin is used
     */
    int originUsed;

    /*
     * Origin's abscissa
     */
    int originX;

    /*
     * Origin's ordinate
     */
    int originY;

    /*
     * Origin axis ordinate
     */
    int originYDirection;

    /*
     * Resolution's used
     */
    int resolutionUsed;

    /*
     * Resolution's abscissa
     */
    int resolutionX;

    /*
     * Resolution's ordinate
     */
    int resolutionY;

    /*
     * Slice image starting X
     */
    char * sliceImageX;

    /*
     * Slice image starting y
     */
    char * sliceImageY;

    /**
     * Is default data type unsigned?
     */
    int defaultUnsignedType;

    /**
     * Is default data type narrow?
     */
    int defaultNarrowType;

    /**
     * Is image height free to be assigned?
     */
    int freeImageHeight;
    
    /**
     * Is image width free to be assigned?
     */
    int freeImageWidth;

    /*
     * Assembly deferred code generated.
     */
    char *deferredEmbedded[MAX_TEMPORARY_STORAGE];

    /*
     * Assembly deferred code generated size.
     */
    int deferredEmbeddedSize[MAX_TEMPORARY_STORAGE];

    /*
     * Temporary storage for thread identifiers.
     */
    char * threadIdentifier[MAX_TEMPORARY_STORAGE];

    /*
     * Last used thread identifier.
     */
    int lastThreadIdentifierUsed;

    /*
     * Temporary storage for note definition.
     */
    char * soundNote[MAX_TEMPORARY_STORAGE];

    /*
     * Temporary storage for note definition.
     */
    int soundNoteValue[MAX_TEMPORARY_STORAGE];

    /*
     * Temporary storage for sound duration..
     */
    char * soundDuration[MAX_TEMPORARY_STORAGE];

    /*
     * Temporary storage for sound duration..
     */
    int soundDurationValue[MAX_TEMPORARY_STORAGE];

    /*
     * Last duration of note.
     */
    int lastSoundNoteDuration;

    /*
     * Is at least one note duration given as symbolic value?
     */
    int atLeastOneSoundNoteDurationSymbolic;

    /*
     * Starting address of frame buffer
     */
    int frameBufferStart;

    /*
     * Starting address of auxiliary frame buffer
     */
    int frameBufferStart2;

    /**
     * Is the INPUT inside a LINE INPUT command?
     */
    int lineInput;
    
    /**
     * Is KEY PRESS SYNC?    
     */
    int keyPressDutyCycle;

    /**
     * Temporary storage for frame width.
     */
    int frameWidth;

    /**
     * Temporary storage for frame height.
     */
    int frameHeight;

    /**
     * Temporary storage for frame offset X.
     */
    int frameOffsetX;

    /**
     * Temporary storage for frame offset Y.
     */
    int frameOffsetY;

    /**
     * Temporary storage for frame origin X.
     */
    int frameOriginX;

    /**
     * Temporary storage for frame origin Y.
     */
    int frameOriginY;

    /**
     * Position of the next bit allocable.
     */
    int bitPosition;

    /**
     * Position of the next byte allocable.
     */
    int bitByte;

    /**
     * Is SYS on a SYSTEM CALL used?
     */
    int sysCallUsed;

    /**
     * Size of the paint bucket
     */
    int paintBucketSize;

    /**
     * Is compression forbidden?
     */
    int compressionForbidden;

    /**
     * Size of the resident RAM.
     */
    int ramSize;

    /**
     * Is output file showed during execution?
     */
    int outputGeneratedFiles;

    /**
     * List of hardware configuration parameters.
     */
    OptionParameterValue    * optionParameters;

    /**
     * List of configuration parameters.
     */
    ConfigureParameters     configureParameters;

    /**
     * Program's options.
     */
    Program program;

    /**
     * Current selected dialect.
     */
    Dialect dialect;

    /**
     * Has CLS been called once?
     */
    int clsCalledOnce;

    /**
     * Is CLS implemented using a slow (but more compatible) alghoritm?
     */
    int clsSlow;

    /**
     * Is full support for keyboard required?
     */
    int keyboardFullSupport;

    /**
     * Current value for X if not given.
     */
    char * optionalX;

    /**
     * Current value for Y if not given.
     */
    char * optionalY;

    /**
     * Is resident overlay detection enabled?
     */
    int residentDetectionEnabled;

    /**
     * Is automatic removal of comments enabled?
     */
    int removeComments;

    /**
     * Current animation type.
     */
    AnimationType animationType;

    /**
     * Current animation delay.
     */
    int animationDelay;

    /**
     * Current animation ease in frames.
     */
    int animationEaseInFrames;

    /**
     * Current animation ease in delay.
     */
    int animationEaseInDelay;

    /**
     * Current animation ease out frames.
     */
    int animationEaseOutFrames;

    /**
     * Current animation ease out delay.
     */
    int animationEaseOutDelay;

    /**
     * Current animation next with ease in.
     */
    int animationNextWithEaseIn;

    /**
     * Current animation wait vertical blank.
     */
    int animationWaitVbl;

    /**
     * Current animation preserve background.
     */
    int animationPreserveBackground;

    /**
     * Current animation reverse.
     */
    int animationReverse;

    /**
     * Current movement delay.
     */
    int movementDelay;

    /**
     * Current movement delta X.
     */
    int movementDeltaX;

    /**
     * Current movement delta Y.
     */
    int movementDeltaY;

    /**
     * Should MID replaced?
     */
    int midReplace;

    /**
     * Should LEFT replaced?
     */
    int leftReplace;

    /**
     * List of loaded SID files.
     */
    SIDFILE * sidFiles;

    /**
     * Address of SID relocation.
     */
    int sidRelocAddress;

    /**
     * Default value for PEN color.
     */
    int defaultPenColor;

    /**
     * Default value for PAPER color.
     */
    int defaultPaperColor;

    /**
     * Is GRAPHICS behaviour similar to ATARI BASIC?
     */
    int graphicsAtariBasicEnabled;

    /**
     * Is left margin behaviour similar to ATARI BASIC?
     */
    int lmarginAtariBasicEnabled;

    /**
     * Is vertical overlap required during scrolling?
     */
    int verticalOverlapRequired;

    /**
     * Is horizontal overlap required during scrolling?
     */
    int horizontalOverlapRequired;

    /**
     * Current scale X.
     */
    int scaleX;

    /**
     * Current scale Y.
     */
    int scaleY;

    /**
     * Current offset X.
     */
    int offsetX;

    /**
     * Current offset Y.
     */
    int offsetY;

    /**
     * Default array size, if missing.
     */
    int defaultArraySize;

    /**
     * Should DRAW command use TSB syntax?
     */
    int drawUsingTsbSyntax;

    /**
     * Should DOJO work directly over FujiNet?
     */
    int dojoOnFujiNet;

    /**
     * Should DOJO work directly over virtualized FujiNet?
     */
    int dojoOnVirtualizedFujiNet;

    /**
     * Is RANDOMIZE TIMER called at least once?
     */
    int randomizeTimerCalled;

    /**
     * Current DOJO channel name.
     */
    char * dojoChannelName;

    /**
     * Current DOJO object name..
     */
    char * dojoObjectName;

    /**
     * Current TRAVEL X.
     */
    char * travelX;

    /**
     * Current TRAVEL XF.
     */
    char * travelXF;

    /**
     * Current array reference for TRAVEL X.
     */
    ArrayReference * travelXAR;

    /**
     * Current TRAVEL Y.
     */
    char * travelY;

    /**
     * Current TRAVEL YF.
     */
    char * travelYF;

    /**
     * Current array reference for TRAVEL Y.
     */
    ArrayReference * travelYAR;

    /**
     * Is transparency used at least once?
     */
    int transparencyUsed;

    /**
     * Is transparency coarse required?
     */
    int transparencyCoarse;

    /**
     * Current expression.
     */
    char * currentExpression;

    /**
     * Current field name.
     */
    char * currentFieldName;

    /**
     * Current field of user defined type.
     */
    Field * currentField;

    /**
     * Current fields values.
     */
    Constant * currentFieldsValues;

    /**
     * CPU optimization configuration.
     */
    CpuOptimization cpuOptimization;

    /**
     * Bank access optimization configuration.
     */
    BankAccessOptimization bankAccessOptimization;

    /**
     * Should PUT IMAGE using IMAGEREF check for validity at each execution?
     */
    int putImageRefUnsafe;

    /**
     * Should PRINT avoid conflicts with IRQ?
     */
    int printSafe;

    /**
     * Should PRINT use the RAW version?
     */
    int printRaw;


    /**
     * Should PUT IMAGE avoid conflicts with IRQ?
     */
    int putImageSafe;

    /**
     * Should GET IMAGE avoid conflicts with IRQ?
     */
    int getImageSafe;

    /**
     * Last absolute address for a DATA section.
     */
    int dataLastAbsoluteAddress;

    /**
     * Are we inside a COPPER list definition?
     */
    int insideCopperList;

    /**
     * List of COPPER lists.
     */
    CopperList * copperList;

    /**
     * Variable used for FLASH command.
     */
    char * flashVars[128];

    /**
     * Index for FLASH command.
     */
    int flashVarsIndex;

    /**
     * Is CHAIN used?
     */
    int chainUsed;

    /**
     * Current max identification for STRIP.
     */
    int currentStripMaxId;

    /**
     * Current defined STRIP.
     */
    Strip   *   currentStrip;

    /**
     * Is GPRINT implemented with inline implementation?
     */
    int gprintInline;
    
    /**
     * CPU stack size.
     */
    int stackSize;

    /**
     * Starting address for CPU stack
     */
    int stackStartAddress;

    /**
     * Is CONSOLE dynamic?
     */
    int dynamicConsole;

    /**
     * Is horizontal scrolling enabled?
     */
    int horizontalScrollOff;

    /**
     * Current number of frames for MOVIE data type.
     */
    int movieFilenamesCount;

    /**
     * Current file names for each frame for MOVIE data type.
     */
    char * movieFilenames[ MAX_MOVIE_FILENAMES ];

    /**
     * Size of MSC1 dictionary.
     */
    int msc1DictionarySize;
    
    /**
     * Is TIMER used?
     */
    int timerUsed;
    
    /**
     * Is EMPTY TILE used?
     */
    int emptyTileUsed;

    /**
     * Is PALETTE used?
     */
    int paletteNeeded;

    /**
     * Is customer IRQ used?
     */
    int customIrqNeeded;

    /**
     * Declared VIDEO OUTPUT standard.
     */
    VideoOutputStandard videoOutputStandard;

    /**
     * Is TICKS PER SECOND used?
     */
    int ticksPerSecondUsed;

    /**
     * Is CLEAR used?
     */
    int clearUsed;

    /**
     * Is WAIT VBL used?
     */
    int waitVblUsed;

    /**
     * Is CONSOLE used?
     */
    int consoleUsed;

    /**
     * Handle to the file opened to write the ASM source (*.asm).
     */
    FILE * asmFile;

    /**
     * Handle to the file opened to write the linker configuration file (*.cfg).
     */
    FILE * configurationFile;

    /**
     * Handle to the file opened to write the list of labels (*.lb2).
     */
    FILE * debuggerLabelsFile;

    /**
     * Handle to the file opened to write the assembly listing.
     */
    FILE * listingFile;

    /**
     * Handle to the file opened to write the number of assembly lines 
     * for each ugBASIC line.
     */
    FILE * additionalInfoFile;

    /**
     * Current buffer used for output.
     */
    int currentBufferOutput;

    /**
     * Buffered output content
     */
    char * bufferOutput[MAX_BUFFERED_OUTPUT];

    /**
     * Buffered output size
     */
    int bufferOutputSize[MAX_BUFFERED_OUTPUT];

} Environment;

#endif
