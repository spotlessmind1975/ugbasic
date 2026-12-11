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
 * @brief Target initialization (`pc1403`) [incomplete]
 *
 * This function for the `pc1403` (Sharp PC-1403) target
 * configures the compilation environment and hardware parameters
 * required to generate executable code for the Sharp PC-1403.
 *
 * @param _environment Pointer to the compilation context/environment,
 *          which contains the target configuration, stack size,
 *          expansion bank options, support for "10-liners,"
 *          variable/address tables, assembly modules, code output
 *          buffers, and the general state of the compiler.
 */

void target_initialization(Environment *_environment) {

  _environment->program.startingAddress = 0xe030;

  banks_init(_environment);

  outhead0("CODESTART2:");

  cpu_call(_environment, "VARINIT");

  cpu_init(_environment);

  pc1403_initialization(_environment);

  deploy_preferred(startup, src_hw_pc1403_startup_asm);

  setup_text_variables(_environment);

  if (_environment->tenLinerRulesEnforced) {
    shell_injection(_environment);
  }
}

void interleaved_instructions(Environment *_environment) {}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_target_initialization() {

  Environment *environment = test_initialize_environment();
  target_initialization(environment);
  assert(environment->program.startingAddress == 0xe030;);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(environment->program.startingAddress == 0xe030;);
  environment_destroy(environment, 1);
}

#endif
