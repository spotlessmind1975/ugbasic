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
 * @brief Link and package the final executable [`c16`]
 *
 * This function constitutes the final linking and packaging phase of
 * the compiler for the Commodore 16 target (`c16`, compatible with
 * the Commodore TED series, including the 16 and Plus/4). Taking the
 * generated assembly source code (MOS 7501) and any
 * embedded resources as input, it produces a `PRG` executable file
 * ready for use on actual hardware or an emulator. It receives the
 * compilation context, which includes the `c16` target configuration,
 * paths to assembly source files and resources, compilation options,
 * the destination path for the `PRG` file, load/start addresses,
 * and program metadata. It assembles the source code and links
 * resources (graphics, audio, data) by assigning them specific
 * addresses within the Commodore 16 memory space. It creates a `PRG`
 * binary file by prepending a 2-byte header—containing the load
 * address in little-endian format (`lo`, `hi`)—to the data/code,
 * ensuring compatibility with the Commodore loader. It adjusts the
 * binary layout, load address, and resource handling to suit the
 * specific requirements of the Commodore 16 (such as its memory
 * map and the standard BASIC/program base address characteristic
 * of the TED family, which differs from other 8-bit Commodore
 * systems).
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

  BUILD_SAFE_REMOVE(_environment, _environment->exeFileName);

  BUILD_CHECK_FILETYPE(_environment, OUTPUT_FILE_TYPE_PRG)

  BUILD_TOOLCHAIN_CC65_GET_EXECUTABLE(_environment, executableName);

  BUILD_TOOLCHAIN_CC65_GET_LISTING_FILE(_environment, listingFileName);

  BUILD_TOOLCHAIN_CC65_EXEC(_environment, "c16", executableName,
                            listingFileName, "-u __EXEHDR__");

  if (_environment->listingFileName) {

    if (_environment->profileFileName && _environment->profileCycles) {
      if (_environment->executerFileName) {
        sprintf(executableName, "%s", _environment->executerFileName);
      } else if (access("run6502.exe", F_OK) == 0) {
        sprintf(executableName, "%s", "run6502.exe");
      } else {
        sprintf(executableName, "%s", "run6502");
      }

      sprintf(commandLine,
              "\"%s\" -X 0000 -R 100d -l 0fff \"%s\" -u \"%s\" -p \"%s\" %d",
              executableName, _environment->exeFileName,
              _environment->listingFileName, _environment->profileFileName,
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
