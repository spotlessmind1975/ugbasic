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

#include "../../ugbc.h"

extern char OUTPUT_FILE_TYPE_AS_STRING[][16];

/**
 * @brief Link and package the final executable [`pccga`]
 *
 * This function constitutes the final linking and packaging phase of
 * the compiler for the `pccga` target—that is, an IBM PC (or
 * x86/MS-DOS-compatible system) equipped with a CGA (Color Graphics
 * Adapter) graphics card. Based on the generated x86 assembly source
 * code and any embedded resources, it produces a `COM`-format executable
 * file, ready to run on MS-DOS/FreeDOS—whether on actual hardware or
 * an emulator. It receives the compilation context, which includes the
 * `pccga` target configuration, paths to the x86 assembly source files
 * and resources, the destination path and options for the output `COM`
 * file, startup addresses/parameters, and program metadata. It assembles
 * the x86 source code and links the resources (such as CGA-compatible
 * graphics, palettes, bitmaps, text, audio, or other data), resolving
 * references and offsets within the memory segment designated for the
 * `COM` format. It creates a "flat binary" file—lacking an EXE
 * header—designed to be loaded by DOS starting at offset `0x0100` of
 * the assigned segment (immediately following the 256-byte PSP, or
 * Program Segment Prefix), with the entry point set at the beginning
 * of the code stream (`ORG 0x0100`). It adapts the binary layout and
 * resource handling to the specific requirements of an x86 PC with a
 * CGA card—such as addressing within the single 64 KB segment
 * characteristic of `COM` files, adhering to the overall segment size
 * limit, and ensuring that graphics and text resources are compatible
 * with the CGA standard.
 *
 * @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */
void target_linkage(Environment *_environment) {

  char commandLine[8 * MAX_TEMPORARY_STORAGE];
  char executableName[MAX_TEMPORARY_STORAGE];
  char binaryName[MAX_TEMPORARY_STORAGE];
  char listingFileName[MAX_TEMPORARY_STORAGE];

  BUILD_CHECK_FILETYPE(_environment, OUTPUT_FILE_TYPE_COM)

  BUILD_SAFE_REMOVE(_environment, _environment->exeFileName);

  BUILD_TOOLCHAIN_NASM_GET_LISTING_FILE(_environment, listingFileName);

  BUILD_TOOLCHAIN_NASM_GET_EXECUTABLE(_environment, executableName);

  BUILD_TOOLCHAIN_NASM_EXEC(_environment, "pccga", executableName,
                            listingFileName, "z80");
}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_target_linkage() {

  {
    Environment *environment = test_source_file("PRINT");
    environment->exeFileName = strdup("test.com");
    environment->outputFileType = OUTPUT_FILE_TYPE_COM;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }

  /////////////////////////////

  {
    Environment *environment = test_source_file("PRINT");
    environment->tenLinerRulesEnforced = 1;
    variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
    environment->exeFileName = strdup("test.com");
    environment->outputFileType = OUTPUT_FILE_TYPE_COM;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }
}

#endif
