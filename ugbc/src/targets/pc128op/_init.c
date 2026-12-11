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
 * @brief Target initialization (`pc128op`)
 *
 * This function for the `pc128op` (Olivetti Prodest PC128) target
 * configures the compilation environment and hardware parameters
 * required to generate executable code for the Olivetti Prodest PC128.
 * It sets up the 6809 CPU and stack, expansion banks, variables and
 * symbols, assembly modules, video/audio chips, and the dedicated
 * runtime. Enables and configures support for code generation and the
 * calling conventions specific to the Motorola 6809 microprocessor,
 * including the definition of the stack size. Configures and prepares
 * the expansion banks designated for this target. Imports and registers
 * the variables `COLORMAPADDRESS`, `TEXTADDRESS`, `DATAPTR`, and
 * `FREE_STRING` within the environment. Prepares the assembly
 * modules—pertaining to target-specific variables and the startup
 * routine—for deployment. Initializes support for the EF936X graphics
 * controller and, if a cartridge equipped with the chip is present, also
 * initializes the SN76489 sound chip. If support for the 10-liner
 * competition is enabled, the corresponding runtime is generated,
 * followed by the reinitialization of variables.
 *
 * @param _environment Pointer to the compilation context/environment,
 *          which contains the target configuration, stack size,
 *          expansion bank options, support for "10-liners,"
 *          variable/address tables, assembly modules, code output
 *          buffers, and the general state of the compiler.

### Expected behavior


### Implementation notes and considerations

* **Conditional presence of the SN76489 cartridge:** Initialization of the
**SN76489** chip depends on the presence of the dedicated sound expansion
cartridge, whereas the **EF936X** chipset is an integral part of the target's
video configuration.
* **6809 stack and expansion banks:** The stack size and the configuration of
expansion banks must remain consistent with the system's memory map and startup
routines.
* **Sequence of startup, variables, and 10-liner runtime:** The reinitialization
of variables—performed after the generation of the *10-liner* runtime—must take
place without altering the stack, the configured expansion banks, or the initial
states of the `EF936X` and `SN76489`.
 */
void target_initialization(Environment *_environment) {

  _environment->program.startingAddress = 0x3000;

  _environment->joystickConfig.notEmulated = 1;

  cpu_init(_environment);
  _environment->stackSize = 256;

  int allowed[] = {6, 5, 4, 3, 2};

  banks_init_extended(_environment, allowed, sizeof(allowed) / sizeof(int),
                      BANK_SIZE);

  outhead1("BASE_SEGMENT EQU $%4.4x", 0x0100 * BASE_SEGMENT);

  variable_import(_environment, "COLORMAPADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COLORMAPADDRESS");
  variable_import(_environment, "TEXTADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "TEXTADDRESS");
  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0);
  variable_global(_environment, "DATAPTR");

  variable_import(_environment, "FREE_STRING", VT_WORD, DSTRING_DEFAULT_SPACE);
  variable_global(_environment, "FREE_STRING");

  deploy_preferred(vars, src_hw_pc128op_vars_asm);
  deploy_preferred(startup, src_hw_pc128op_startup_asm);

  outline0("JSR PC128OPSTARTUP");
  outline0("JSR PC128OPAUDIOSTARTUP");

  setup_text_variables(_environment);

  ef936x_initialization(_environment);
  sn76489m_initialization(_environment);

  if (_environment->tenLinerRulesEnforced) {
    outline0("LDS #$2FFF");
    if (_environment->tenLinerRulesEnforced) {
      shell_injection(_environment);
    }
    outline0("LDS #$A000");
    cpu_call(_environment, "VARINIT");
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
  assert(environment->program.startingAddress == 0x3000);
  assert(environment->joystickConfig.notEmulated == 1);
  assert(environment->stackSize = 256);
  assert(environment->expansionBanks != NULL);
  Bank *last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 6);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(environment->program.startingAddress == 0x3000);
  assert(environment->joystickConfig.notEmulated == 1);
  assert(environment->stackSize = 256);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 6);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);
}

#endif
