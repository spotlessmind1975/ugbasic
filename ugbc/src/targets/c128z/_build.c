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
 * @brief Link and package the final executable [`c128z`]
 *
 * This function constitutes the final linking and packaging
 * phase of the compiler for the `c128z` target—that is, the
 * Commodore 128 configuration based on the Zilog Z80
 * processor. Taking the Z80 assembly source code and any
 * embedded resources as input, it produces a `PRG` executable
 * file ready for use on actual hardware or an emulator.
 * It receives the compilation context, which includes the `c128z`
 * target configuration, paths to Z80 assembly source files and
 * resources, the output path and options for the `PRG` file,
 * program entry points/parameters, and metadata. It assembles
 * the Z80 source code and links resources (data, graphics, audio,
 * tables) by assigning them specific addresses within the
 * Commodore 128’s Z80 memory space. It creates a `PRG` binary file
 * by prepending a 2-byte header—containing the load address in
 * little-endian format (`lo`, `hi`)—to the data/code, ensuring
 * compatibility with the Commodore loader. It aligns the binary
 * layout, load/start addresses, and resource integration with
 * the specific requirements of Z80 execution on the Commodore
 * 128.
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
  char diskName[MAX_TEMPORARY_STORAGE];
  char listingFileName[MAX_TEMPORARY_STORAGE];
  char binaryName2[MAX_TEMPORARY_STORAGE];

  BUILD_CHECK_FILETYPE(_environment, OUTPUT_FILE_TYPE_PRG)

  BUILD_SAFE_REMOVE(_environment, _environment->exeFileName);

  BUILD_TOOLCHAIN_Z88DK_GET_EXECUTABLE_Z80ASM(_environment, executableName);

  BUILD_TOOLCHAIN_Z88DK_GET_LISTING_FILE(_environment, listingFileName);

  BUILD_TOOLCHAIN_Z88DK_EXEC(_environment, "c128", executableName,
                             listingFileName, "z80");

  char *p;

  strcopy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    *(p + 1) = 'b';
    *(p + 2) = 'i';
    *(p + 3) = 'n';
    *(p + 4) = 0;
  }
  TRACE2("  renaming %s to %s", binaryName, _environment->exeFileName);
  BUILD_SAFE_MOVE(_environment, binaryName, _environment->exeFileName);

  strcopy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    strcpy(p, ".o");
    system_remove_safe(_environment, binaryName);
  }

  strcopy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    strcpy(p, ".def");
    system_remove_safe(_environment, binaryName);
  }

  strcopy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    strcpy(p, ".map");
    system_remove_safe(_environment, binaryName);
  }

  strcopy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    strcpy(p, ".sym");
    system_remove_safe(_environment, binaryName);
  }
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
    environment->exeFileName = strdup("test.prg");
    environment->outputFileType = OUTPUT_FILE_TYPE_PRG;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }

  /////////////////////////////

  {
    Environment *environment = test_source_file("PRINT");
    environment->tenLinerRulesEnforced = 1;
    variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
    environment->exeFileName = strdup("test.prg");
    environment->outputFileType = OUTPUT_FILE_TYPE_PRG;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }
}

#endif
