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
 * @brief Target finalization (`c128`)
 *
 * This function concludes the assembly code generation phase for
 * the Commodore 128 target (`c128`, based on an 8-bit architecture
 * with a MOS 8510 CPU). It receives a pointer to the compilation
 * context, and completes the assembly output stream prior to the
 * assembly and binary creation process for the C128. It completes
 * and emits hardware-support routines for the two primary chips
 * managed by this target: VIC-II (finalizes tables, graphics
 * routines, sprite/raster management, or hooks to VIC registers
 * that were left open or conditional during the program's compilation)
 * and SID (cncludes or emits sound-control routines for envelopes,
 * waveforms, filters, channels, and frequency/audio interrupt management).
 * The objective is to include only those blocks required by the code
 * actually being compiled, thereby minimizing memory footprint.
 * It incorporates or generates symbolic definitions, constants,
 * and conditional assembly directives based on the state captured
 * environment (e.g., flags for utilized features, memory/banking
 * configurations, video modes, or active options), ensuring that
 * the assembler includes or excludes specific segments consistently.
 *
 * @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */
void target_finalization(Environment *_environment) {

  vic2_finalization(_environment);
  sid_finalization(_environment);

  deploy(vars2, src_hw_c128_vars2_asm);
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
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  environment->vestigialConfig.palettePreserve = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  target_finalization(environment);
  environment_destroy(environment, 1);
}

#endif
