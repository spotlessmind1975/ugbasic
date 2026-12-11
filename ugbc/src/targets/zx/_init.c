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
 * @brief Target initialization (`zx`)
 *
 * This function for the `zx` target (Sinclair ZX Spectrum 48K) configures
 * the compilation environment and reference parameters for generating
 * executable code for the ZX Spectrum 48K, setting up the Z80 CPU,
 * variables and symbols, startup assembly modules, and a dedicated
 * runtime. Enables and configures support for code generation and the
 * conventions required for the Zilog Z80 microprocessor. Imports and
 * registers the following variables within the environment:
 * `TIMERRUNNING`, `TIMERSTATUS`, `TIMERCOUNTER`, `TIMERINIT`,
 * `TIMERADDRESS`, `COLORMAPADDRESS`, `USING`, `PLOTCPE`, `IMAGEX`,
 * `IMAGEY`, `IMAGEY2`, `IMAGEW`, `IMAGEH`, `IMAGEH2`, `IMAGEF`,
 * `IMAGET`, `IRQVECTOR`, `IRQVECTORREADY`, `DATAPTR`, `ZXTIMER`,
 * `SCANCODEREAD`, `KEYBOARDPRESSED`, `KEYBOARDACTUAL`,
 * `KEYBOARDELAPSED`, `KEYBOARDASFSTATE`, `KEYBOARDQUEUEWPOS`,
 * `KEYBOARDQUEUERPOS`, `KEYBOARDQUEUE`, `KEYBOARDINKEY`,
 * `KEYBOARDSHIFT`, `DOJOERROR`, and `VBLSYNC`. Prepares the assembly
 * modules associated with the target's startup routine for deployment.
 * If support for the "10-liner" competition is enabled, it generates
 * the corresponding runtime and subsequently re-initializes the
 * variables.
 *
 * @param _environment Pointer to the compilation context/environment,
 *      which contains the target configuration, support for "10-liner"
 *      programs, variable/address tables, assembly modules, the code
 *      output buffer, and the general state of the compiler.
 */
void target_initialization(Environment *_environment) {

  banks_init(_environment);

  variable_import(_environment, "TIMERRUNNING", VT_BYTE, 0);
  variable_global(_environment, "TIMERRUNNING");
  variable_import(_environment, "TIMERSTATUS", VT_BYTE, 0);
  variable_global(_environment, "TIMERSTATUS");
  variable_import(_environment, "TIMERCOUNTER", VT_BUFFER, 16);
  variable_global(_environment, "TIMERCOUNTER");
  variable_import(_environment, "TIMERINIT", VT_BUFFER, 16);
  variable_global(_environment, "TIMERINIT");
  variable_import(_environment, "TIMERADDRESS", VT_BUFFER, 16);
  variable_global(_environment, "TIMERADDRESS");

  variable_import(_environment, "COLORMAPADDRESS", VT_ADDRESS, 0x5800);
  variable_global(_environment, "COLORMAPADDRESS");
  variable_import(_environment, "USING", VT_BYTE, 0);

  variable_import(_environment, "PLOTCPE", VT_BYTE, 0);
  variable_global(_environment, "PLOTCPE");

  variable_import(_environment, "IMAGEX", VT_BYTE, 0);
  variable_global(_environment, "IMAGEX");
  variable_import(_environment, "IMAGEY", VT_BYTE, 0);
  variable_global(_environment, "IMAGEY");
  variable_import(_environment, "IMAGEY2", VT_BYTE, 0);
  variable_global(_environment, "IMAGEY2");
  variable_import(_environment, "IMAGEW", VT_WORD, 0);
  variable_global(_environment, "IMAGEW");
  variable_import(_environment, "IMAGEH", VT_BYTE, 0);
  variable_global(_environment, "IMAGEH");
  variable_import(_environment, "IMAGEH2", VT_BYTE, 0);
  variable_global(_environment, "IMAGEH2");
  variable_import(_environment, "IMAGEF", VT_BYTE, 0);
  variable_global(_environment, "IMAGEF");
  variable_import(_environment, "IMAGET", VT_BYTE, 0);
  variable_global(_environment, "IMAGET");

  variable_import(_environment, "IRQVECTOR", VT_BUFFER, 3);
  variable_global(_environment, "IRQVECTOR");
  variable_import(_environment, "IRQVECTORREADY", VT_BYTE, 0);
  variable_global(_environment, "IRQVECTORREADY");

  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0);
  variable_global(_environment, "DATAPTR");

  variable_import(_environment, "ZXTIMER", VT_WORD, 0);
  variable_global(_environment, "ZXTIMER");

  variable_import(_environment, "SCANCODEREAD", VT_BUFFER, 16);
  variable_global(_environment, "SCANCODEREAD");

  variable_import(_environment, "KEYBOARDPRESSED", VT_BYTE, 0);
  variable_global(_environment, "KEYBOARDPRESSED");

  variable_import(_environment, "KEYBOARDACTUAL", VT_BYTE, 0xff);
  variable_global(_environment, "KEYBOARDACTUAL");

  variable_import(_environment, "KEYBOARDELAPSED", VT_BYTE, 0);
  variable_global(_environment, "KEYBOARDELAPSED");

  variable_import(_environment, "KEYBOARDASFSTATE", VT_BYTE, 0);
  variable_global(_environment, "KEYBOARDASFSTATE");

  variable_import(_environment, "KEYBOARDQUEUEWPOS", VT_BYTE, 0);
  variable_global(_environment, "KEYBOARDQUEUEWPOS");

  variable_import(_environment, "KEYBOARDQUEUERPOS", VT_BYTE, 0);
  variable_global(_environment, "KEYBOARDQUEUERPOS");

  variable_import(_environment, "KEYBOARDQUEUE", VT_BUFFER, 10);
  variable_global(_environment, "KEYBOARDQUEUE");

  variable_import(_environment, "KEYBOARDINKEY", VT_BYTE, 0xff);
  variable_global(_environment, "KEYBOARDINKEY");

  variable_import(_environment, "KEYBOARDSHIFT", VT_BYTE, 0);
  variable_global(_environment, "KEYBOARDSHIFT");

  variable_import(_environment, "DOJOERROR", VT_BYTE, 0);
  variable_global(_environment, "DOJOERROR");

  variable_import(_environment, "VBLSYNC", VT_BYTE, 0);
  variable_global(_environment, "VBLSYNC");

  cpu_init(_environment);
  _environment->program.startingAddress = 0x8000;
  _environment->stackStartAddress = 0x7fe8;
  _environment->stackSize = _environment->stackStartAddress - 0x4000;

  deploy_deferred(startup, src_hw_zx_startup_asm);

  setup_text_variables(_environment);

  zx_initialization(_environment);

  if (_environment->tenLinerRulesEnforced) {
    shell_injection(_environment);
    cpu_call(_environment, "VARINIT");
  }
}

void interleaved_instructions(Environment *_environment) {

} /****************************************************************************
   * UNIT TEST SECTION
   ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_target_initialization() {

  Environment *environment = test_initialize_environment();
  target_initialization(environment);
  assert(environment->expansionBanks == NULL);
  assert(environment->program.startingAddress == 0x8000);
  assert(environment->stackStartAddress == 0x7fe8);
  assert(environment->stackSize == environment->stackStartAddress - 0x4000);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "PLOTCPE") != NULL);
  assert(variable_find(environment->variables, "IMAGEX") != NULL);
  assert(variable_find(environment->variables, "IMAGEY") != NULL);
  assert(variable_find(environment->variables, "IMAGEY2") != NULL);
  assert(variable_find(environment->variables, "IMAGEW") != NULL);
  assert(variable_find(environment->variables, "IMAGEH") != NULL);
  assert(variable_find(environment->variables, "IMAGEH2") != NULL);
  assert(variable_find(environment->variables, "IMAGEF") != NULL);
  assert(variable_find(environment->variables, "IMAGET") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "ZXTIMER") != NULL);
  assert(variable_find(environment->variables, "SCANCODEREAD") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDPRESSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDACTUAL") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDELAPSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDASFSTATE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUEWPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUERPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDINKEY") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDSHIFT") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  assert(variable_find(environment->variables, "VBLSYNC") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(environment->expansionBanks == NULL);
  assert(environment->program.startingAddress == 0x8000);
  assert(environment->stackStartAddress == 0x7fe8);
  assert(environment->stackSize == environment->stackStartAddress - 0x4000);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "PLOTCPE") != NULL);
  assert(variable_find(environment->variables, "IMAGEX") != NULL);
  assert(variable_find(environment->variables, "IMAGEY") != NULL);
  assert(variable_find(environment->variables, "IMAGEY2") != NULL);
  assert(variable_find(environment->variables, "IMAGEW") != NULL);
  assert(variable_find(environment->variables, "IMAGEH") != NULL);
  assert(variable_find(environment->variables, "IMAGEH2") != NULL);
  assert(variable_find(environment->variables, "IMAGEF") != NULL);
  assert(variable_find(environment->variables, "IMAGET") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "ZXTIMER") != NULL);
  assert(variable_find(environment->variables, "SCANCODEREAD") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDPRESSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDACTUAL") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDELAPSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDASFSTATE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUEWPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUERPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDINKEY") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDSHIFT") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  assert(variable_find(environment->variables, "VBLSYNC") != NULL);
  environment_destroy(environment, 1);
}

#endif
