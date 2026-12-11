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
 * @brief Target initialization (`cocob`)
 *
 * This function for the `coco` target (TRS-80 Color Computer 1/2) configures
 * the compilation environment and the target hardware to generate executable
 * code for Tandy TRS-80 Color Computer 1/2 systems. It prepares the CPU,
 * stack, variables, symbols, assembly modules, video/audio chips, and the
 * dedicated runtime. Enables and configures support for code generation and
 * the calling conventions of the Hitachi 6309 microprocessor, including the
 * setup of the stack size. Imports and registers the variables
 * `COLORMAPADDRESS`, `TEXTADDRESS`, `DATAPTR`, and `FREE_STRING` within the
 * environment. Prepares the assembly modules—covering variables, interrupt
 * handling, and the target's startup routine—for deployment. Initializes the
 * MC6847 video chip (handling alphanumeric and graphic modes, colors, and
 * screen memory) and the SN76489 sound chip (used to support the Game Master
 * Cartridge, if applicable). If support for the "10-liner" competition is
 * enabled, it generates the corresponding runtime and subsequently
 * re-initializes the variables.
 *
 * @param _environment Pointer to the compilation context/environment, which
 *      contains the target configuration, stack size, active options (such as
 *      support for "10-liners"), variable/address tables, assembly modules,
 *      code output buffers, and the general state of the compiler.
 */
void target_initialization(Environment *_environment) {

  cpu_init(_environment);
  _environment->program.startingAddress = 0x2a00;
  _environment->stackSize = 512;

  banks_init(_environment);

  variable_import(_environment, "COLORMAPADDRESS", VT_ADDRESS, 0xa000);
  variable_global(_environment, "COLORMAPADDRESS");
  variable_import(_environment, "TEXTADDRESS", VT_ADDRESS, 0x0400);
  variable_global(_environment, "TEXTADDRESS");
  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0);
  variable_global(_environment, "DATAPTR");

  variable_import(_environment, "FREE_STRING", VT_WORD, DSTRING_DEFAULT_SPACE);
  variable_global(_environment, "FREE_STRING");

  // outline0("ORG $2A00");
  // outline0("JMP CODESTART");
  // outhead0("IRQSTACK rzb 512");
  // outhead0("CODESTART");
  // outline0("LDS #IRQSTACK");
  // outline0("STA $FFDF");

  deploy_preferred(vars, src_hw_cocob_vars_asm);
  deploy_preferred(irq, src_hw_cocob_irq_asm);
  deploy_preferred(startup, src_hw_cocob_startup_asm);

  outline0("JSR COCOBSTARTUP");

  setup_text_variables(_environment);

  c6847b_initialization(_environment);
  cpu_call(_environment, "COCOBAUDIO1STARTUP");
  sn76489m_initialization(_environment);

  if (_environment->tenLinerRulesEnforced) {
    shell_injection(_environment);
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
  assert(environment->program.startingAddress == 0x2a00);
  assert(environment->stackSize == 512);
  assert(environment->expansionBanks == NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  ////////////////////////////////

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  environment_setup_embedded(environment);
  target_initialization(environment);
  assert(environment->program.startingAddress == 0x2a00);
  assert(environment->stackSize == 512);
  assert(environment->expansionBanks == NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);
}

#endif
