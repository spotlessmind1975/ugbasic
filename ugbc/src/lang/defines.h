#ifndef __UGBASICDEFINES__
#define __UGBASICDEFINES__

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
 * @brief Current ugBASIC version
 *
 * The X.Y.Z format corresponds to semantic versioning (SemVer), a standard 
 * used in software to communicate the scope of changes between one release 
 * and the next:
 *
 *  * X (Major): Changes that are incompatible with previous versions 
 *               ("breaking changes") or significant rewrites.
 *  * Y (Minor): New features added in a backward-compatible manner; 
 *               this typically resets "Z" to zero.
 *  * Z (Patch): Bug fixes or minor, backward-compatible improvements.
 *
 */

#define UGBASIC_VERSION                 "1.18.2"

#ifdef _WIN32
    #define PATH_SEPARATOR              '\\'
    #define PATH_SEPARATOR_AS_STRING    "\\"
#else

    /**
    * @brief Default separator for the host filesystem (as character).
    *
    * Standard C (ISO C) does not define a built-in macro or constant for 
    * the filesystem path separator. Instead, the separator depends on the 
    * target operating system: on Unix / Linux / macOS is / (forward slash),
    * whilte on Windows is \ (backslash). We define here our own macro at 
    * compile time, based on the target OS. 
    */

    #define PATH_SEPARATOR              '/'

    /**
    * @brief Default separator for the host filesystem (as string).
    *
    * Standard C (ISO C) does not define a built-in macro or constant for 
    * the filesystem path separator. Instead, the separator depends on the 
    * target operating system: on Unix / Linux / macOS is / (forward slash),
    * whilte on Windows is \ (backslash). We define here our own macro at 
    * compile time, based on the target OS. 
    */

    #define PATH_SEPARATOR_AS_STRING    "/"
#endif

/**
* @brief Default size of temporary storage
*
* Specify the size (in bytes) of a temporary memory space provides a symbolic, centralized, 
* and easily modifiable capacity for work buffers, staging areas, or temporary 
* storage used during processing (for instance, in parsers, optimizers, or 
* code generators). This constant is used widely. Enclosing the value in 
* parentheses and specifying the type helps prevent operator precedence issues 
* or overflows when the macro is used in arithmetic expressions or comparisons.
* This constant does not occupy memory itself, and it prevents accidental runtime 
* modifications and ensures consistency across allocations or capacity limits 
* throughout the module.
*/
#define MAX_TEMPORARY_STORAGE           (1024U)

/**
* @brief Maximum number of consoles
*
* It pecifies the maximum number of independent consoles that can be defined, and it
* serves as a symbolic, centralized limit. It is used to size arrays, state tables, 
* contexts, or structures dedicated to each console managed by the program or compiler.
* This represents a potential upper limit (maximum capacity) rather than the number 
* of consoles currently active at any given moment. Enclosing the value in parentheses 
* and using an unsigned suffix (`U`) helps prevent operator precedence issues and avoids 
* potential conflicts when comparing signed and unsigned types. Using the same macro 
* for static allocations, iteration loops, and bounds checking eliminates "magic numbers" 
* scattered throughout the code and allows the limit to be updated in a single location.
* Finally, since the constant defines only the theoretical maximum capacity, it is 
* paired—at runtime or during processing—with a counter that tracks the number of 
* consoles actually instantiated or enabled.
*/
#define MAX_CONSOLES                    (4U)

/**
* @brief Maximum number of dimensions for each array
*
* This constant specifies the maximum number of array dimensions establishes 
* a symbolic, centralized limit. This limit is used for sizing index tables, 
* defining bounds for each axis, calculating strides/multipliers, or structuring 
* the metadata for multidimensional arrays within the compiler or runtime environment.
* The value represents the upper limit on the number of indices supported for a single 
* array—distinct from the actual size (extent) along each individual index.
* Enclosing the value in parentheses and defining it as an unsigned constant helps 
* avoid operator precedence issues in expressions and ensures the limit is compatible 
* with the types typically used for dimension counts.
* Using the same macro when validating declarations, allocating arrays for 
* bounds/extents, or writing loops to calculate offsets prevents the use of 
* "magic numbers" scattered throughout the codebase.
*/
#define MAX_ARRAY_DIMENSIONS            256

#define MAX_PARAMETERS                  256
#define MAX_PALETTE                     256
#define MAX_TILESETS                    256
#define MAX_NESTED_ARRAYS               16
#define MAX_PROCEDURES                  4096
#define MAX_RESIDENT_SHAREDS            128
#define PROTOTHREAD_DEFAULT_COUNT       16
#define MAX_BUFFERED_OUTPUT             16
#define MAX_FRAMES_PER_STRIP            32
#define MAX_MOVIE_FILENAMES             256


#endif
