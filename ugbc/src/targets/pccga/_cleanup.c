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

void target_prepare_finalization(Environment *_environment) {}

/**
 *  @brief Target finalization (`pccga`)
 *
 * This function concludes the assembly code generation phase for the IBM PC
 * with a CGA card target (`pccga`). It receives a pointer to the
 * compilation context, and finalizes the assembly file prior to
 * the assembly, linking, and binary/executable generation stages for
 * the IBM PC CGA platform. It completes and emits the routines,
 * tables, and hooks associated with the **CGA** card that remained
 * pending or conditional during the program's compilation.
 * Only the components required by the program are included, ensuring
 * that no superfluous code is present in the final binary.
 * If the compiled program does not define any multithreaded routines
 * or procedures (managed by the runtime/scheduler), the function
 * emits a small stub code—a minimal or empty routine that returns
 * immediately—for the symbols or hooks expected by the runtime or
 * the linker. This prevents linking errors that would otherwise
 * occur due to unresolved multithreaded symbols.
 *
 * @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */
void target_finalization(Environment *_environment) {

  cga_finalization(_environment);

  if (!_environment->anyProtothread) {
    outhead0("PROTOTHREADINIT:");
    outline0("RET");
  }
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
  char *expected = "PROTOTHREADINIT:\n"
                   "\tRET\n";
  char *obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  environment->vestigialConfig.palettePreserve = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  target_finalization(environment);
  expected = "PROTOTHREADINIT:\n"
             "\tRET\n";
  obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);
}

#endif
