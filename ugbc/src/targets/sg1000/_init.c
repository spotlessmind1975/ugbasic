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
 * @brief Target initialization (`sg1000`)
 *
 * ThIS function for the `sg1000` target (SEGA SG-1000) configures the
 * compilation environment and hardware parameters required to generate
 * executable code for the SEGA SG-1000 system. It prepares the Z80 CPU,
 * stack, variables, symbols, startup assembly modules, video/audio
 * chips, and the dedicated runtime. Enables and configures support for
 * code generation and conventions specific to the Zilog Z80 CPU,
 * including the definition of the stack size and its starting address.
 * Imports and registers the following variables within the environment:
 * `PPIKEYBOARD`, `VDP60HZ`, `IRQVECTOR`, `IRQVECTORREADY`,
 * `TIMERRUNNING`, `TIMERSTATUS`,
 * `TIMERCOUNTER`, `TIMERINIT`, `TIMERADDRESS`, `COLORMAPADDRESS`,
 * `TEXTADDRESS`, `TILESADDRESS`, `USING`, `COPYOFBITMAPADDRESS`,
 * `COPYOFCOLORMAPADDRESS`, `COPYOFTEXTADDRESS`, `COPYOFTILESADDRESS`,
 * `SG1000TIMER`, and `DATAPTR`. Prepares the assembly modules related
 * to the target's startup routine for deployment. Initializes support
 * for the TMS9918 video chip (video mode, VRAM, colors, and sprites)
 * and the SN76489 sound chip (tone/noise channels and envelopes).
 *
 * @param _environment Pointer to the compilation context/environment,
 *      which contains the target configuration, stack size and starting
 *      address, variable/address tables,
 *      assembly modules, code emission buffers, and the general state
 *      of the compiler.
 */
void target_initialization(Environment *_environment) {

  _environment->program.startingAddress = 0x145;

  _environment->audioConfig.async = 1;

  variable_import(_environment, "PPIKEYBOARD", VT_BYTE, 0);
  variable_global(_environment, "PPIKEYBOARD");

  variable_import(_environment, "VDP60HZ", VT_BYTE, 0);
  variable_global(_environment, "VDP60HZ");

  variable_import(_environment, "IRQVECTOR", VT_BUFFER, 3);
  variable_global(_environment, "IRQVECTOR");
  variable_import(_environment, "IRQVECTORREADY", VT_BYTE, 0);
  variable_global(_environment, "IRQVECTORREADY");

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

  variable_import(_environment, "COLORMAPADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COLORMAPADDRESS");
  variable_import(_environment, "TEXTADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "TEXTADDRESS");
  variable_import(_environment, "TILESADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "TILESADDRESS");
  variable_import(_environment, "USING", VT_BYTE, 0);

  variable_import(_environment, "COPYOFBITMAPADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COPYOFBITMAPADDRESS");
  variable_import(_environment, "COPYOFCOLORMAPADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COPYOFCOLORMAPADDRESS");
  variable_import(_environment, "COPYOFTEXTADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COPYOFTEXTADDRESS");
  variable_import(_environment, "COPYOFTILESADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COPYOFTILESADDRESS");

  variable_import(_environment, "SG1000TIMER", VT_WORD, 0);
  variable_global(_environment, "SG1000TIMER");

  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0);
  variable_global(_environment, "DATAPTR");

  cpu_init(_environment);
  _environment->stackStartAddress = 0xc700;
  _environment->stackSize =
      _environment->stackStartAddress - _environment->program.startingAddress;

  outline0("CALL PROTOTHREADINIT");
  outline0("CALL SG1000STARTUP");
  outline0("CALL SG1000STARTUP2");

  deploy_preferred(startup, src_hw_sg1000_startup_asm);
  deploy_preferred(startup2, src_hw_sg1000_startup2_asm);

  setup_text_variables(_environment);

  tms9918_initialization(_environment);
  sn76489z_initialization(_environment);

  cpu_compare_and_branch_8bit_const(_environment, "LASTVAR", 0x42,
                                    "CODESTARTRUN", 1);

  outline0("CALL OOMHALT");

  outhead0("CODESTARTRUN:");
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
  assert(environment->program.startingAddress = 0x305);
  assert(environment->stackStartAddress = 0xc700);
  assert(environment->stackSize = environment->stackStartAddress -
                                  environment->program.startingAddress);
  assert(variable_find(environment->variables, "PPIKEYBOARD") != NULL);
  assert(variable_find(environment->variables, "VDP60HZ") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "SG1000TIMER") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(environment->audioConfig.async == 1);
  assert(environment->program.startingAddress = 0x305);
  assert(environment->stackStartAddress = 0xc700);
  assert(environment->stackSize = environment->stackStartAddress -
                                  environment->program.startingAddress);
  assert(variable_find(environment->variables, "PPIKEYBOARD") != NULL);
  assert(variable_find(environment->variables, "VDP60HZ") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "SG1000TIMER") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
}

#endif
