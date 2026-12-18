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

/****************************************************************************
 * INCLUDE SECTION
 ****************************************************************************/

#include "../../ugbc.h"

/****************************************************************************
 * CODE SECTION
 ****************************************************************************/

extern char OUTPUT_FILE_TYPE_AS_STRING[][16];

/**
 * @brief Link and package the final executable [`d64b`]
 *
 * This function constitutes the final linking and packaging phase of the
 * compiler for the `d64b` target—the Dragon 32. Taking the generated 6309
 * assembly source code and any embedded resources as input, it produces a
 * `BIN` binary file, ready to be loaded onto an emulator or compatible
 * hardware. It receives the compilation context, which includes the `d64b`
 * target configuration, paths to the 6309 assembly source files and
 * resources, the destination path and options for the output `BIN` file,
 * load/start addresses, and program metadata. It assembles the
 * Hitachi 6309 source code and links resources (graphics, audio, data)
 * by assigning them specific addresses within the Dragon 32's memory
 * space. It produces an executable in a block-based binary format, which
 * is compatible with the system's binary loading mechanism and emulators.
 * It adapts the binary layout, memory addresses, and resource management
 * to the specific requirements of the Dragon 32 (including its memory map,
 * system routines/conventions, and available RAM addresses). It checks
 *  the parameters within `_environment`, the availability of the 6309
 * assembly source code and resources, and the destination path for the
 * `BIN` file. It assembles the 6309 code and embeds external assets into
 * their respective memory segments. It serializes the segments into `BIN`
 * blocks (`0x00`) and appends a startup trailer (`0xFF`) containing the
 * initial execution address. It saves the `BIN` file to the path specified
 * in `_environment` and releases any temporary buffers or intermediate
 * resources.
 *
 * @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */

void target_linkage(Environment *_environment) {

  char commandLine[8 * MAX_TEMPORARY_STORAGE];
  char executableName[MAX_TEMPORARY_STORAGE];
  char listingFileName[MAX_TEMPORARY_STORAGE];

  BUILD_CHECK_FILETYPE(_environment, OUTPUT_FILE_TYPE_BIN)

  BUILD_SAFE_REMOVE(_environment, _environment->exeFileName);

  BUILD_TOOLCHAIN_ASM6809_GET_EXECUTABLE(_environment, executableName);

  BUILD_TOOLCHAIN_ASM6809_GET_LISTING_FILE(_environment, listingFileName);

  BUILD_TOOLCHAIN_ASM6809EXEC(_environment, "-3 -D", 10240, executableName,
                              listingFileName);

  if (_environment->listingFileName) {

    if (_environment->profileFileName && _environment->profileCycles) {
      if (_environment->executerFileName) {
        sprintf(executableName, "%s", _environment->executerFileName);
      } else if (access("run6309.exe", F_OK) == 0) {
        sprintf(executableName, "%s", "run6309.exe");
      } else {
        sprintf(executableName, "%s", "run6309");
      }

      sprintf(commandLine,
              "\"%s\" -i \"%s\" -R 2800 -b -l 27f7 \"%s\" -p \"%s\" %d",
              executableName, _environment->listingFileName,
              _environment->exeFileName, _environment->profileFileName,
              _environment->profileCycles ? _environment->profileCycles
                                          : 1000000);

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
    environment->exeFileName = strdup("test.bin");
    environment->outputFileType = OUTPUT_FILE_TYPE_BIN;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }

  /////////////////////////////

  {
    Environment *environment = test_source_file("PRINT");
    environment->tenLinerRulesEnforced = 1;
    variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
    environment->exeFileName = strdup("test.bin");
    environment->outputFileType = OUTPUT_FILE_TYPE_BIN;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }
}

#endif
