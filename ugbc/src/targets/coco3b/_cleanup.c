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

void target_prepare_finalization(Environment *_environment) {}

/**
 * @brief Target finalization (`coco3b`)
 *
 * This function concludes the assembly code emission phase for the
 * TRS-80 Color Computer 3 target (`coco3b`, based on the Hitachi 6309
 * microprocessor). It receives a pointer to the compilation context
 * and completes the assembly source code prior to the assembly, linking,
 * and binary generation stages for the CoCo. It completes or emits
 * routines, tables, and hooks associated with these two chips—elements
 * that may have been left open or conditional during the compilation
 * process: GIME, where it finalizes video routines for alphanumeric,
 * semi-graphic, and graphic modes covering resolutions, colors/CSS,
 * frame buffer addressing, and the configuration of VDG pins/registers;
 * SN76489, where it concludes or emits control routines for tone and
 * noise generation across the PSG channels, synchronized with the sound
 * features utilized by the program. If the program does not use 1-bit
 * audio (e.g., bit-banging the DAC/integrated audio output), the function
 * generates a small stub (a minimal or empty routine that returns
 * immediately) for any symbols or references required by the runtime
 * or linker. This prevents linking errors that would otherwise occur
 * due to undefined audio-related symbols. If necessary, it incorporates
 * or generates an assembly (ASM) block containing symbols, constants,
 * and conditional definitions—based on the state (such as active feature
 * flags, utilized video/audio resources, or configuration parameters)—
 * ensuring that the assembler includes only what is actually needed.
 *
 * @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */
void target_finalization(Environment *_environment) {

  gime_finalization(_environment);
  if (!_environment->deployed.audio1startup) {
    cpu_label(_environment, "coco3bBAUDIO1STARTUP");
    cpu_return(_environment);
  }
  sn76489m_finalization(_environment);

  deploy(vars2, src_hw_coco3b_vars2_asm);
}

void target_analysis(Environment *_environment) {}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_target_finalization() {

  Environment *environment = test_initialize_environment();
  target_initialization(environment);
  target_finalization(environment);
  char *expected = "coco3bBAUDIO1STARTUP\n"
                   "\tRTS";
  char *obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  environment->vestigialConfig.palettePreserve = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  target_finalization(environment);
  expected = "coco3bBAUDIO1STARTUP\n"
             "\tRTS";
  obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);
}

#endif
