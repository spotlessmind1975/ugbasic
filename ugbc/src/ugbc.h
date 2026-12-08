#ifndef __UGBASIC__
#define __UGBASIC__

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

/*! @mainpage ugBASIC - REFERENCE MANUAL
 *
 * @section intro_sec Introduction
 *
 * This documentation is intended for anyone wishing to extend the compiler 
 * to include new instructions, new build targets, and support other hardware.
 * However, it is not suitable for those who simply want to use the ugBASIC 
 * language, for which you should refer to the [USER MANUAL](https://retroprogramming.iwashere.eu/ugbasic:user).
 */

/****************************************************************************
 * INCLUDE SECTION 
 ****************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <unistd.h>
#include <math.h>

#include "libs/tsx.h"
#include "libs/tmx.h"
#include "libs/sid_file.h"

/****************************************************************************
 * DECLARATIONS AND DEFINITIONS SECTION 
 ****************************************************************************/

#include "lang/prototypes.h"
#include "lang/defines.h"
#include "lang/macros.h"
#include "lang/symbols.h"
#include "lang/embeddeds.h"
#include "lang/deployeds.h"
#include "lang/structures.h"
#include "lang/errors.h"
#include "lang/warnings.h"
#include "lang/compiler.h"
#include "lang/instructions.h"

#if defined(__atari__) 
    #define targetDescription "ATARI 400/800"
    #define defaultExtension "xex"
    #include "../src-generated/modules_atari.h"
    #include "hw/6502.h"
    #include "hw/antic.h"
    #include "hw/gtia.h"
    #include "hw/pokey.h"
    #include "hw/atari.h"
#elif defined(__atarixl__) 
    #define targetDescription "ATARI XL/XEGS"
    #define defaultExtension "xex"
    #include "../src-generated/modules_atarixl.h"
    #include "hw/6502.h"
    #include "hw/antic.h"
    #include "hw/gtia.h"
    #include "hw/pokey.h"
    #include "hw/atari.h"
#elif defined(__c128__)
    #define targetDescription "Commodore 128 (MOS 8510 native)"
    #define defaultExtension "prg"
    #include "../src-generated/modules_c128.h"
    #include "hw/6502.h"
    #include "hw/vic2.h"
    #include "hw/sid.h"
    #include "hw/cia.h"
    #include "hw/c128.h"
    #include "outputs/d64.h"
#elif defined(__c128z__)
    #define targetDescription "Commodore 128 (ZILOG Z80 native)"
    #define defaultExtension "prg"
    #include "../src-generated/modules_c128z.h"
    #include "hw/z80.h"
    #include "hw/vdcz.h"
    #include "hw/sidz.h"
    #include "hw/c128z.h"
#elif defined(__c16__)
    #define targetDescription "Commodore 16"
    #define defaultExtension "prg"
    #include "../src-generated/modules_c16.h"
    #include "hw/6502.h"
    #include "hw/ted.h"
    #include "hw/c16.h"
#elif defined(__c64__) 
    #define targetDescription "Commodore 64"
    #define defaultExtension "prg"
    #include "../src-generated/modules_c64.h"
    #include "hw/6502.h"
    #include "hw/vic2.h"
    #include "hw/sid.h"
    #include "hw/c64.h"
    #include "hw/cia.h"
    #include "outputs/d64.h"
#elif defined(__c64reu__)
    #define targetDescription "Commodore 64 + REU"
    #define defaultExtension "d64"
    #include "../src-generated/modules_c64reu.h"
    #include "hw/6502.h"
    #include "hw/vic2.h"
    #include "hw/sid.h"
    #include "hw/cia.h"
    #include "hw/c64reu.h"
    #include "outputs/d64.h"
#elif defined(__coco__)
    #define targetDescription "TRS-80 Color Computer 1/2 (Motorola 6809)"
    #define defaultExtension "dsk"
    #include "../src-generated/modules_coco.h"
    #include "hw/6809.h"
    #include "hw/6847.h"
    #include "hw/pia.h"
    #include "hw/coco.h"
    #include "hw/sn76489m.h"
    #include "outputs/decb.h"
#elif defined(__cocob__)
    #define targetDescription "TRS-80 Color Computer 1/2 (Motorola 6309)"
    #define defaultExtension "dsk"
    #include "../src-generated/modules_cocob.h"
    #include "hw/6309.h"
    #include "hw/6847b.h"
    #include "hw/pia.h"
    #include "hw/cocob.h"
    #include "hw/sn76489m.h"
    #include "outputs/decb.h"
#elif defined(__coco3__)
    #define targetDescription "TRS-80 Color Computer 3 (Motorola 6809)"
    #define defaultExtension "dsk"
    #include "../src-generated/modules_coco3.h"
    #include "hw/6809.h"
    #include "hw/gime.h"
    #include "hw/pia.h"
    #include "hw/coco3.h"
    #include "hw/sn76489m.h"
    #include "outputs/decb.h"
#elif defined(__coco3b__)
    #define targetDescription "TRS-80 Color Computer 3 (Motorola 6309)"
    #define defaultExtension "dsk"
    #include "../src-generated/modules_coco3b.h"
    #include "hw/6309.h"
    #include "hw/gime.h"
    #include "hw/pia.h"
    #include "hw/coco3b.h"
    #include "hw/sn76489m.h"
    #include "outputs/decb.h"
#elif defined(__coleco__)
    #define targetDescription "ColecoVision"
    #define defaultExtension "rom"
    #include "../src-generated/modules_coleco.h"
    #include "hw/z80.h"
    #include "hw/coleco.h"
    #include "hw/tms9918.h"
    #include "hw/sn76489z.h"
#elif defined(__cpc__)
    #define targetDescription "Amstrad CPC 664"
    #define defaultExtension "dsk"
    #include "../src-generated/modules_cpc.h"
    #include "hw/z80.h"
    #include "hw/cpc.h"
    #include "hw/ay8910.h"
#elif defined(__d32__) 
    #define targetDescription "Dragon 32 (Motorola 6809)"
    #define defaultExtension "bin"
    #include "../src-generated/modules_d32.h"
    #include "hw/6809.h"
    #include "hw/6847.h"
    #include "hw/pia.h"
    #include "hw/d32.h"
#elif defined(__d32b__) 
    #define targetDescription "Dragon 32 (Motorola 6309)"
    #define defaultExtension "bin"
    #include "../src-generated/modules_d32b.h"
    #include "hw/6309.h"
    #include "hw/6847b.h"
    #include "hw/pia.h"
    #include "hw/d32b.h"
#elif defined(__d64__) 
    #define targetDescription "Dragon 64 (Motorola 6809)"
    #define defaultExtension "bin"
    #include "../src-generated/modules_d64.h"
    #include "hw/6809.h"
    #include "hw/6847.h"
    #include "hw/pia.h"
    #include "hw/d64.h"
#elif defined(__d64b__)
    #define targetDescription "Dragon 64 (Motorola 6309)"
    #define defaultExtension "bin"
    #include "../src-generated/modules_d64b.h"
    #include "hw/6309.h"
    #include "hw/6847b.h"
    #include "hw/pia.h"
    #include "hw/d64b.h"
#elif defined(__gb__)
    #define targetDescription "Gameboy"
    #define defaultExtension "gb"
    #include "../src-generated/modules_gb.h"
    #include "hw/sm83.h"
    #include "hw/gb.h"
#elif defined(__mo5__) 
    #define targetDescription "Thomson MO5"
    #define defaultExtension "k7"
    #include "../src-generated/modules_mo5.h"
    #include "hw/6809.h"
    #include "hw/ef936x.h"
    #include "hw/mo5.h"
#elif defined(__msx1__)
    #define targetDescription "MSX"
    #define defaultExtension "rom"
    #include "../src-generated/modules_msx1.h"
    #include "hw/z80.h"
    #include "hw/msx1.h"
    #include "hw/tms9918.h"
    #include "hw/ay8910.h"
#elif defined(__pc128op__) 
    #define targetDescription "PC128 Olivetti Prodest / Thomson MO6"
    #define defaultExtension "k7"
    #include "../src-generated/modules_pc128op.h"
    #include "hw/6809.h"
    #include "hw/ef936x.h"
    #include "hw/pc128op.h"
    #include "hw/sn76489m.h"
#elif defined(__pc1403__)
    #define targetDescription "Sharp PC-1403"
    #define defaultExtension "ram"
    #include "../src-generated/modules_pc1403.h"
    #include "hw/sc61860.h"
    #include "hw/pc1403.h"
#elif defined(__pccga__)
    #define targetDescription "PC IBM (CGA)"
    #define defaultExtension "com"
    #include "../src-generated/modules_pccga.h"
    #include "hw/8086.h"
    #include "hw/cga.h"
    #include "hw/pccga.h"
#elif defined(__plus4__)
    #define targetDescription "Commodore PLUS/4"
    #define defaultExtension "prg"
    #include "../src-generated/modules_plus4.h"
    #include "hw/6502.h"
    #include "hw/ted.h"
    #include "hw/plus4.h"
#elif defined(__sc3000__)
    #define targetDescription "SEGA SC-3000"
    #define defaultExtension "rom"
    #include "../src-generated/modules_sc3000.h"
    #include "hw/z80.h"
    #include "hw/sc3000.h"
    #include "hw/tms9918.h"
    #include "hw/sn76489z.h"
#elif defined(__sg1000__)
    #define targetDescription "SEGA SG-1000"
    #define defaultExtension "rom"
    #include "../src-generated/modules_sg1000.h"
    #include "hw/z80.h"
    #include "hw/sg1000.h"
    #include "hw/tms9918.h"
    #include "hw/sn76489z.h"
#elif defined(__to8__) 
    #define targetDescription "Thomson TO8"
    #define defaultExtension "k7"
    #include "../src-generated/modules_to8.h"
    #include "hw/6809.h"
    #include "hw/ef936x.h"
    #include "hw/to8.h"
#elif defined(__vg5000__)
    #define targetDescription "Philips VG5000"
    #define defaultExtension "k7"
    #include "../src-generated/modules_vg5000.h"
    #include "hw/z80.h"
    #include "hw/vg5000.h"
    #include "hw/ef9345.h"
#elif defined(__vic20__)
    #define targetDescription "Commodore VIC-20"
    #define defaultExtension "prg"
    #include "../src-generated/modules_vic20.h"
    #include "hw/6502.h"
    #include "hw/vic1.h"
    #include "hw/vic20.h"
    #include "outputs/d64.h"
#elif defined(__vz200__)
    #define targetDescription "VTech Laser200/210/305/310"
    #define defaultExtension "vz"
    #include "../src-generated/modules_vz200.h"
    #include "hw/z80.h"
    #include "hw/vz200.h"
    #include "hw/6847z.h"
#elif defined(__zx__)
    #define targetDescription "ZX Spectrum 48K"
    #define defaultExtension "tap"
    #include "../src-generated/modules_zx.h"
    #include "hw/z80.h"
    #include "hw/zx.h"
#endif

#ifdef CPU_BIG_ENDIAN
    #define ENDIANESSVALUE 1    /* big endian */
    #define IMAGE_GET_WIDTH( buffer, offset, width ) \
        if ( IMAGE_WIDTH_SIZE == 1 ) { \
            width = buffer[offset+IMAGE_WIDTH_OFFSET]; \
        } else { \
            width = 256*buffer[offset+IMAGE_WIDTH_OFFSET] + buffer[offset+IMAGE_WIDTH_OFFSET+1]; \
        }
    #define IMAGE_GET_HEIGHT( buffer, offset, height ) \
        if ( IMAGE_HEIGHT_SIZE == 1 ) { \
            height = buffer[offset+IMAGE_HEIGHT_OFFSET]; \
        } else { \
            height = 256*buffer[offset+IMAGE_HEIGHT_OFFSET] + buffer[offset+IMAGE_HEIGHT_OFFSET+1]; \
        }
#else
    #define ENDIANESSVALUE 0    /* little endian */
    #define IMAGE_GET_WIDTH( buffer, offset, width ) \
        if ( IMAGE_WIDTH_SIZE == 1 ) { \
            width = buffer[offset+IMAGE_WIDTH_OFFSET]; \
        } else { \
            width = buffer[offset+IMAGE_WIDTH_OFFSET] + 256 * buffer[offset+IMAGE_WIDTH_OFFSET+1]; \
        }
    #define IMAGE_GET_HEIGHT( buffer, offset, height ) \
        if ( IMAGE_HEIGHT_SIZE == 1 ) { \
            height = buffer[offset+IMAGE_HEIGHT_OFFSET]; \
        } else { \
            height = buffer[offset+IMAGE_HEIGHT_OFFSET] + 256 * buffer[offset+IMAGE_HEIGHT_OFFSET+1]; \
        }
#endif

#ifdef __BETA__
    #define BETAVALUE 1
#else
    #define BETAVALUE 0
#endif

#if defined(_TEST)

    Environment * test_source_file( char * _source );
    Environment * test_initialize_environment( );
    char * test_get_asm_file( Environment * _environment );

    int suite_option_dialect( );
    int suite_option_video_output( );
    int suite_file_storage( );
    
#endif

#endif
