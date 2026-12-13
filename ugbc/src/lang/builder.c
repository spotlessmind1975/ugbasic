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
 * distributed under the License is distribut ed on an "AS IS" BASIS,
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

#include "../ugbc.h"

/**
 * @brief Cleanup of intermediate files
 *
 * This function handles the cleanup of temporary and intermediate
 * files created during the direct compilation of an ugBASIC program
 * into a final executable format (such as a ROM image for a cartridge,
 * a disk image, or a binary file). It is invoked only when the
 * compilation process directly produces an executable or a target image.
 * If the user requests only the assembly code—without generating a final e
 * xecutable—this function is not called, thereby preserving the assembly
 * output. It deletes support files generated during the build pipeline,
 * including: the assembly source file produced by the compiler,
 * configuration files or scripts for the linker (or assembler/packager).
 *
 * @param _environment Pointer to the current compilation context,
 *    containing configurations, file paths, target options,
 *    and the state of the build environment—all of which are necessary
 *    to identify and delete the generated files.
 */
void target_cleanup(Environment *_environment) {
  if (_environment->configurationFileName) {
    remove(_environment->configurationFileName);
  }
  if (_environment->asmFileName) {
    remove(_environment->asmFileName);
  }
}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_target_cleanup() {
  Environment *environment = test_initialize_environment();
  environment->configurationFileName = test_temp_name("cfg");
  environment->asmFileName = test_temp_name("asm");
  environment->exeFileName = test_temp_name("xex");
  test_touch_file(environment->configurationFileName);
  test_touch_file(environment->asmFileName);
  test_touch_file(environment->exeFileName);
  target_cleanup(environment);
  assert(access(environment->configurationFileName, F_OK) != 0);
  assert(access(environment->asmFileName, F_OK) != 0);
  assert(access(environment->exeFileName, F_OK) == 0);
  environment_destroy(environment, 1);
}

int test_target_linkage();

int suite_builder() {

  // target_cleanup
  test_target_cleanup();

  // target_linkage
  test_target_linkage();
}

#endif