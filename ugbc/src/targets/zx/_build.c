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
 * @brief Link and package the final executable [`zx`]
 *
 * This function constitutes the final linking and packaging phase of
 * the compiler for the `zx` target—specifically, the Sinclair ZX Spectrum
 * 48K. Taking the generated Z80 assembly source code and any embedded
 * resources as input, it produces a `TAP` file—a format representing a
 * magnetic tape/cassette—ready for use on actual hardware, via audio
 * interfaces/devices, or within an emulator. It receives the compilation
 * context, which includes the `zx` target configuration, paths to Z80
 * assembly source files and resources, the destination path and options
 * for the output `TAP` file, load/execution addresses, and program
 * metadata. It assembles the Z80 source code and links resources (such
 * as graphics, screen data, UDG/sprites, audio/beeper data, etc.),
 * assigning them to specific addresses within the ZX Spectrum’s 48 KB
 * RAM memory space. It packages binary blocks into the `TAP` standard.
 * Each block is preceded by a 2-byte length field (in little-endian
 * format) and includes an initial flag, the actual data, and an XOR
 * checksum byte. It typically organizes the file into a header and a
 * data/machine-code block—optionally including a BASIC loader—so
 * that the system’s `LOAD` command can correctly load and execute the
 * program. It adheres to the ZX Spectrum 48K memory map (system ROM
 * up to `0x3FFF` and user RAM from `0x4000` to `0xFFFF`, including
 * the video/attribute area starting at `0x4000`), ensuring no overlaps
 * occur between code, resources, the stack, and system areas.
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

  BUILD_CHECK_FILETYPE(_environment, OUTPUT_FILE_TYPE_TAP)

  BUILD_SAFE_REMOVE(_environment, _environment->exeFileName);

  BUILD_TOOLCHAIN_Z88DK_GET_EXECUTABLE_Z80ASM(_environment, executableName);

  BUILD_TOOLCHAIN_Z88DK_GET_LISTING_FILE(_environment, listingFileName);

  BUILD_TOOLCHAIN_Z88DK_EXEC(_environment, "zx", executableName,
                             listingFileName, "z80");

  char *p;

  if (_environment->listingFileName) {
    strcopy(binaryName, _environment->asmFileName);
    p = strstr(binaryName, ".asm");
    if (p) {
      *(p + 1) = 'l';
      *(p + 2) = 'i';
      *(p + 3) = 's';
      *(p + 4) = 0;
    }
    TRACE2("  renaming %s to %s", binaryName, _environment->listingFileName);
    BUILD_SAFE_MOVE(_environment, binaryName, _environment->listingFileName);
  }

  strcopy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    *(p + 1) = 'b';
    *(p + 2) = 'i';
    *(p + 3) = 'n';
  }

  BUILD_TOOLCHAIN_Z88DK_GET_EXECUTABLE_APPMAKE(_environment, executableName);

  char pipes[256];

#ifdef _WIN32
  strcopy(pipes, ">nul 2>nul");
#else
  strcopy(pipes, ">/dev/null 2>/dev/null");
#endif

  sprintf(commandLine, "\"%s\" +zx --org 32768 -b \"%s\"", executableName,
          binaryName);

  p = strstr(binaryName, ".bin");
  if (p) {
    *(p + 1) = 't';
    *(p + 2) = 'a';
    *(p + 3) = 'p';
  }

  if (system_call(_environment, commandLine)) {
    printf("The compilation of assembly program failed.\n\n");
    return;
  };

  system_remove_safe(_environment, _environment->exeFileName);

  BUILD_SAFE_MOVE(_environment, binaryName, _environment->exeFileName);

  if (_environment->listingFileName) {
    TRACE1("  listing file = %s", _environment->listingFileName);
    strcopy(binaryName, _environment->asmFileName);
    TRACE1("  binary file = %s", binaryName);
    p = strstr(binaryName, ".asm");
    if (p) {
      *p = 0;
      --p;
      strcat(p, ".lis");
      TRACE2("  rename %s to %s", binaryName, _environment->listingFileName);
      BUILD_SAFE_MOVE(_environment, binaryName, _environment->listingFileName);
    }

    if (_environment->profileFileName && _environment->profileCycles) {

      char binaryName2[MAX_TEMPORARY_STORAGE];
      strcopy(binaryName2, _environment->asmFileName);
      char *p = strstr(binaryName2, ".asm");
      if (p) {
        *(p + 1) = 'b';
        *(p + 2) = 'i';
        *(p + 3) = 'n';
      }

      strcopy(binaryName, _environment->profileFileName);
      if (_environment->executerFileName) {
        sprintf(executableName, "%s", _environment->executerFileName);
      } else if (access("runz80.exe", F_OK) == 0) {
        sprintf(executableName, "%s", "runz80.exe");
      } else {
        sprintf(executableName, "%s", "runz80");
      }

      sprintf(commandLine,
              "\"%s\" -c -p \"%s\" %d -l 8000 \"%s\" -R 8000 -u \"%s\" \"%s\"",
              executableName, binaryName,
              _environment->profileCycles ? _environment->profileCycles
                                          : 1000000,
              binaryName2, _environment->listingFileName, pipes);

      if (system_call(_environment, commandLine)) {
        printf("The profiling of assembly program failed.\n\n");
        return;
      };
    }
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
    environment->exeFileName = strdup("test.tap");
    environment->outputFileType = OUTPUT_FILE_TYPE_TAP;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }

  /////////////////////////////

  {
    Environment *environment = test_source_file("PRINT");
    environment->tenLinerRulesEnforced = 1;
    variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
    environment->exeFileName = strdup("test.tap");
    environment->outputFileType = OUTPUT_FILE_TYPE_TAP;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }
}

#endif
