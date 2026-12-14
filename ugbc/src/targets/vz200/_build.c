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

#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>

extern char OUTPUT_FILE_TYPE_AS_STRING[][16];

/**
 * @brief Link and package the final executable [`vz200`]
 *
 * This function constitutes the final linking and packaging phase of the
 * compiler for the `to8` target—specifically the VZ-200.
 *
 * @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */
void target_linkage(Environment *_environment) {

  Storage *storage = _environment->storage;

  char temporaryPath[MAX_TEMPORARY_STORAGE];
  strcpy(temporaryPath, _environment->temporaryPath);
  strcat(temporaryPath, " ");
  temporaryPath[strlen(temporaryPath) - 1] = PATH_SEPARATOR;
  strcat(temporaryPath, "vz");
#ifdef _WIN32
  mkdir(temporaryPath);
#else
  mkdir(temporaryPath, 0777);
#endif
  strcat(temporaryPath, " ");
  temporaryPath[strlen(temporaryPath) - 1] = PATH_SEPARATOR;

  char commandLine[8 * MAX_TEMPORARY_STORAGE];
  char executableName[MAX_TEMPORARY_STORAGE];
  char binaryName[MAX_TEMPORARY_STORAGE];
  char diskName[MAX_TEMPORARY_STORAGE];
  char listingFileName[MAX_TEMPORARY_STORAGE];
  char binaryName2[MAX_TEMPORARY_STORAGE];

  BUILD_CHECK_FILETYPE(_environment, OUTPUT_FILE_TYPE_VZ)

  BUILD_SAFE_REMOVE(_environment, _environment->exeFileName);

  BUILD_TOOLCHAIN_Z88DK_GET_EXECUTABLE_Z80ASM(_environment, executableName);

  BUILD_TOOLCHAIN_Z88DK_GET_LISTING_FILE(_environment, listingFileName);

  BUILD_TOOLCHAIN_Z88DK_EXEC(_environment, "vz200", executableName,
                             listingFileName, "z80");

  char *p;

  if (_environment->listingFileName) {
    strcpy(binaryName, _environment->asmFileName);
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

  strcpy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    *(p + 1) = 'o';
    *(p + 2) = 0;
  }
  system_remove_safe(_environment, binaryName);

  strcpy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    *(p + 1) = 'b';
    *(p + 2) = 'i';
    *(p + 3) = 'n';
    *(p + 4) = 0;
  }

  strcpy(binaryName2, _environment->exeFileName);

  system_remove_safe(_environment, binaryName2);

  TRACE2("  renaming %s to %s", binaryName, binaryName2);

  BUILD_SAFE_MOVE(_environment, binaryName, binaryName2);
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
    environment_destroy(environment, 1);
  }
}

#endif
