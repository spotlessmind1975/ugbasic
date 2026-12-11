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

extern char OUTPUT_FILE_TYPE_AS_STRING[][16];

/**
 * @brief Target initialization (`mo5`)
 *
 * This function for the `mo5` target (Thomson MO5) configures the compilation
 * environment and the target hardware to generate executable code for the
 * Thomson MO5 system. It prepares the 6809 CPU and stack, memory expansion
 * banks, variables and symbols, assembly modules, the graphics chip, and
 * the dedicated runtime. Enables and configures support for code generation
 * and the calling conventions of the Motorola 6809 microprocessor, including
 * the definition of the stack size and its starting address. If support for
 * Thomson MO5-specific expansions is requested, it configures and prepares
 * the corresponding memory/expansion banks. Imports and registers the variables
 * `COLORMAPADDRESS`, `TEXTADDRESS`, `DATAPTR`, and `FREE_STRING` within the
 * environment. Prepares the assembly modules—related to variables and the
 * target's startup routine—for deployment. Initializes support for the
 * EF936X graphics chip (handling video memory, graphics/color modes, and
 * drawing operations on the Thomson MO5). If support for the "10-liner"
 * competition is enabled, it generates the corresponding runtime and
 * subsequently re-initializes the variables.
 *
 * @param _environment Pointer to the compilation context/environment,
 *      containing the target configuration, starting address and stack
 *      size, options for MO5 expansions, support for "10-liners,"
 *      variable/address tables, assembly modules, the code output
 *      buffer, and the general state of the compiler.
 */
void target_initialization(Environment *_environment) {

  _environment->program.startingAddress = 0x3000;
  cpu_init(_environment);
  _environment->stackStartAddress = 0xa000;
  _environment->stackSize = 512;

  int *bankIds = NULL;
  int bankMax = 0;
  int bankCount = 0;

  switch (_environment->ramSize) {
  case 512:
    bankMax = 32; /* 0...31 = 32 banks */
    break;
  case 64:
    bankMax = 4; /* 0...3 = 4 banks */
    break;
  case 0:
    bankMax = -1;
    break;
  default:
    CRITICAL_INVALID_RAM_SIZE(_environment->ramSize);
    break;
  }

  if (bankMax != -1) {

    bankIds = malloc(sizeof(int) * bankMax);

    for (int i = 0; i < bankMax; ++i) {
      bankIds[i] = bankMax - (i)-1;
      ++bankCount;
    }

    banks_init_extended(_environment, bankIds, bankCount, BANK_SIZE);
  }

  outhead1("BASE_SEGMENT EQU $%4.4x", 0x0100 * BASE_SEGMENT);

  variable_import(_environment, "COLORMAPADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COLORMAPADDRESS");
  variable_import(_environment, "TEXTADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "TEXTADDRESS");
  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0);
  variable_global(_environment, "DATAPTR");

  variable_import(_environment, "FREE_STRING", VT_WORD, DSTRING_DEFAULT_SPACE);
  variable_global(_environment, "FREE_STRING");

  deploy_preferred(vars, src_hw_mo5_vars_asm);
  deploy_preferred(startup, src_hw_mo5_startup_asm);

  outline0("JSR MO5STARTUP");

  setup_text_variables(_environment);

  ef936x_initialization(_environment);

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
  assert(environment->program.startingAddress = 0x3000);
  assert(environment->stackStartAddress = 0xa000);
  assert(environment->stackSize = 512);
  assert(environment->expansionBanks == NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->ramSize = 64;
  target_initialization(environment);
  assert(environment->program.startingAddress = 0x3000);
  assert(environment->stackStartAddress = 0xa000);
  assert(environment->stackSize = 512);
  assert(environment->expansionBanks != NULL);
  Bank *last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 3);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->ramSize = 512;
  target_initialization(environment);
  assert(environment->program.startingAddress = 0x3000);
  assert(environment->stackStartAddress = 0xa000);
  assert(environment->stackSize = 512);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 31);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  ////////////////////////////////

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(environment->program.startingAddress = 0x3000);
  assert(environment->stackStartAddress = 0xa000);
  assert(environment->stackSize = 512);
  assert(environment->expansionBanks == NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->ramSize = 64;
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(environment->program.startingAddress = 0x3000);
  assert(environment->stackStartAddress = 0xa000);
  assert(environment->stackSize = 512);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 3);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->ramSize = 512;
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(environment->program.startingAddress = 0x3000);
  assert(environment->stackStartAddress = 0xa000);
  assert(environment->stackSize = 512);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 31);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);
}

#endif
