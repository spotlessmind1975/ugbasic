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

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

extern char OUTPUT_FILE_TYPE_AS_STRING[][16];

/**
 * @brief Link and package the final executable [`mo5`]
 *
 * This function constitutes the final linking and packaging phase of the
 * compiler for the `mo5` target—specifically the Thomson MO5. Taking
 * the generated 6809E assembly source code and any embedded resources
 * as input, it produces a file in `K7` format, which functions as a
 * cassette/tape medium for loading onto actual hardware or via an
 * emulator. It receives the compilation context, which includes the
 * `mo5` target configuration, paths to the 6809E assembly source files
 * and resources, the destination path and options for the output `K7`
 * file, as well as loading/execution addresses and program metadata.
 * It assembles the Motorola 6809E source code and links the necessary
 * resources (such as MO5 graphics/screen data, audio, and other data),
 * assigning them to specific addresses within the system's memory space.
 * It packages the binary code and resources into the block/record structure
 * characteristic of the Thomson MO5 `K7` cassette format. This includes the
 * file/program header, data/memory blocks, checksums/end-of-file delimiters,
 * and the loading or execution addresses required by the system. It adjusts
 * the memory layout, block segmentation, and loading parameters to align
 * with the specific architecture of the Thomson MO5 (including its RAM/ROM
 * map, tape-loading conventions, and graphics/audio resource requirements).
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

  if ((_environment->outputFileType != OUTPUT_FILE_TYPE_K7_ORIGINAL) &&
      (_environment->outputFileType != OUTPUT_FILE_TYPE_K7_NEW)) {
    CRITICAL_UNSUPPORTED_OUTPUT_FILE_TYPE(
        OUTPUT_FILE_TYPE_AS_STRING[_environment->outputFileType]);
  }

  BUILD_SAFE_REMOVE(_environment, _environment->exeFileName);

  BUILD_TOOLCHAIN_ASM6809_GET_EXECUTABLE(_environment, executableName);

  BUILD_TOOLCHAIN_ASM6809_GET_LISTING_FILE(_environment, listingFileName);

  BUILD_TOOLCHAIN_ASM6809EXEC(_environment, "-B", 10240, executableName,
                              listingFileName);

  if (_environment->listingFileName) {

    if (_environment->profileFileName && _environment->profileCycles) {
      if (_environment->executerFileName) {
        sprintf(executableName, "%s", _environment->executerFileName);
      } else if (access("run6809.exe", F_OK) == 0) {
        sprintf(executableName, "%s", "run6809.exe");
      } else {
        sprintf(executableName, "%s", "run6809");
      }

      sprintf(commandLine,
              "\"%s\" -i \"%s\" -R 3000 -b -l 3000 \"%s\" -p \"%s\" %d",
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

  if (_environment->outputFileType == OUTPUT_FILE_TYPE_K7_NEW) {
    convertbintok7(_environment);
  } else {
    convertbintok7_original(_environment);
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
    environment->exeFileName = strdup("test.k7");
    environment->outputFileType = OUTPUT_FILE_TYPE_K7_NEW;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }

  {
    Environment *environment = test_source_file("PRINT");
    environment->exeFileName = strdup("test.k7");
    environment->outputFileType = OUTPUT_FILE_TYPE_K7_ORIGINAL;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }

  /////////////////////////////

  {
    Environment *environment = test_source_file("PRINT");
    environment->tenLinerRulesEnforced = 1;
    variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
    environment->exeFileName = strdup("test.k7");
    environment->outputFileType = OUTPUT_FILE_TYPE_K7_NEW;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }

  {
    Environment *environment = test_source_file("PRINT");
    environment->tenLinerRulesEnforced = 1;
    variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
    environment->exeFileName = strdup("test.k7");
    environment->outputFileType = OUTPUT_FILE_TYPE_K7_ORIGINAL;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }
}

#endif
