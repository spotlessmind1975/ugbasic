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
 * @brief Target initialization (`cpc`)
 *
 * This function for the `cpc` target (Amstrad CPC 664) configures
 * the compilation environment and the target hardware to generate
 * executable code for the Amstrad CPC 664 system. It sets up the
 * Z80 CPU, the stack, variables and symbols, assembly modules,
 * graphics/sound chips, and the dedicated runtime. Enables and
 * configures support for code generation and the calling conventions
 * for the Zilog Z80 CPU, including the definition of the initial
 * stack address and its size. Imports and registers the following
 * variables within the environment: `DLOADERROR`, `TIMERRUNNING`,
 * `TIMERSTATUS`, `TIMERCOUNTER`, `TIMERINIT`, `TIMERADDRESS`,
 * `COLORMAPADDRESS`, `TEXTADDRESS`, `TILESADDRESS`, `USING`,
 * `COPYOFBITMAPADDRESS`, `COPYOFCOLORMAPADDRESS`, `COPYOFTEXTADDRESS`,
 * `COPYOFTILESADDRESS`, `CPCTIMER`, `IRQVECTOR`, `IRQVECTORREADY`,
 * `KBDCHAR`, `DATAPTR`, `AY8910TIMER`, `CLINEX`, `CLINEY`, `PLOTCPE`,
 * and `DOJOERROR`. Prepares the assembly modules associated with
 * the target's variables for deployment. Initializes the CPC
 * subsystem/chipset (video mode, palette/gate array, CRTC, screen
 * memory) and the AY-3-8910 sound chip (three tone channels, noise,
 * envelope, and I/O ports). If support for the 10-liner competition
 * is enabled, the corresponding runtime is generated, followed by the
 * re-initialization of variables.
 *
 * @param _environment Pointer to the compilation context/environment,
 *          which contains the target configuration, the initial stack
 *          address and size, active options (such as "10-liner" support),
 *          variable/address tables, assembly modules, the code output
 *          buffer, and the general state of the compiler.
 */
void target_initialization(Environment *_environment) {

  _environment->audioConfig.async = 1;

  banks_init(_environment);

  variable_import(_environment, "DLOADERROR", VT_BYTE, 0);
  variable_global(_environment, "DLOADERROR");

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

  variable_import(_environment, "COLORMAPADDRESS", VT_ADDRESS, 0xc000);
  variable_global(_environment, "COLORMAPADDRESS");
  variable_import(_environment, "TEXTADDRESS", VT_ADDRESS, 0xc000);
  variable_global(_environment, "TEXTADDRESS");
  variable_import(_environment, "TILESADDRESS", VT_ADDRESS, 0xc000);
  variable_global(_environment, "TILESADDRESS");
  variable_import(_environment, "USING", VT_BYTE, 0);

  variable_import(_environment, "COPYOFBITMAPADDRESS", VT_ADDRESS, 0xc000);
  variable_global(_environment, "COPYOFBITMAPADDRESS");
  variable_import(_environment, "COPYOFCOLORMAPADDRESS", VT_ADDRESS, 0xc000);
  variable_global(_environment, "COPYOFCOLORMAPADDRESS");
  variable_import(_environment, "COPYOFTEXTADDRESS", VT_ADDRESS, 0xc000);
  variable_global(_environment, "COPYOFTEXTADDRESS");
  variable_import(_environment, "COPYOFTILESADDRESS", VT_ADDRESS, 0xc000);
  variable_global(_environment, "COPYOFTILESADDRESS");

  variable_import(_environment, "CPCTIMER", VT_WORD, 0);
  variable_global(_environment, "CPCTIMER");

  variable_import(_environment, "IRQVECTOR", VT_BUFFER, 3);
  variable_global(_environment, "IRQVECTOR");
  variable_import(_environment, "IRQVECTORREADY", VT_BYTE, 0);
  variable_global(_environment, "IRQVECTORREADY");

  variable_import(_environment, "KBDCHAR", VT_BYTE, 0);
  variable_global(_environment, "KBDCHAR");

  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0);
  variable_global(_environment, "DATAPTR");

  variable_import(_environment, "AY8910TIMER", VT_BUFFER, 8);
  variable_global(_environment, "AY8910TIMER");

  variable_import(_environment, "CLINEX", VT_BYTE, 0);
  variable_global(_environment, "CLINEX");

  variable_import(_environment, "CLINEY", VT_BYTE, 0);
  variable_global(_environment, "CLINEY");

  variable_import(_environment, "PLOTCPE", VT_BYTE, 0);
  variable_global(_environment, "PLOTCPE");

  variable_import(_environment, "DOJOERROR", VT_BYTE, 0);
  variable_global(_environment, "DOJOERROR");

  _environment->stackStartAddress = 0xc000;

  outhead0("CODESTART:")
      outline1("LD SP, $%4.4x", _environment->stackStartAddress);

  deploy_preferred(cpcvars, src_hw_cpc_vars_asm);
  deploy_preferred(cpcvarsGraphic, src_hw_cpc_vars_graphic_asm);

  cpu_init(_environment);
  _environment->program.startingAddress = 0x100;
  _environment->stackSize =
      _environment->stackStartAddress - _environment->program.startingAddress;

  outline0("CALL PROTOTHREADINIT");

  setup_text_variables(_environment);

  cpc_initialization(_environment);
  ay8910_initialization(_environment);

  outline0("CALL CPCSTARTUP");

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
  assert(environment->audioConfig.async == 1);
  assert(environment->expansionBanks == NULL);
  assert(environment->program.startingAddress = 0x100);
  assert(environment->stackSize ==
         environment->stackStartAddress - environment->program.startingAddress);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "DLOADERROR") != NULL);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "CPCTIMER") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "AY8910TIMER") != NULL);
  assert(variable_find(environment->variables, "CLINEX") != NULL);
  assert(variable_find(environment->variables, "CLINEY") != NULL);
  assert(variable_find(environment->variables, "PLOTCPE") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  environment_destroy(environment, 1);

  ////////////////////////////////

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  setup_text_variables(environment);
  target_initialization(environment);
  assert(environment->audioConfig.async == 1);
  assert(environment->expansionBanks == NULL);
  assert(environment->program.startingAddress = 0x100);
  assert(environment->stackSize ==
         environment->stackStartAddress - environment->program.startingAddress);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "DLOADERROR") != NULL);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "CPCTIMER") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "AY8910TIMER") != NULL);
  assert(variable_find(environment->variables, "CLINEX") != NULL);
  assert(variable_find(environment->variables, "CLINEY") != NULL);
  assert(variable_find(environment->variables, "PLOTCPE") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  environment_destroy(environment, 1);
}

#endif
