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
 * @brief
 *
 * The function for the `c128z` target (Commodore 128 in Z80 CPU mode)
 * configures the compilation environment and the target hardware to generate
 * executable code for the Commodore 128 system when operating with the Zilog
 * Z80. It prepares the CPU, any available memory expansion, variables and
 * symbols, assembly modules, graphics/sound chips, and the dedicated runtime.
 * Enables and configures support for code generation and conventions specific
 * to the Z80 CPU (aligned with the CPU initialization logic described in the
 * target specification). If a geoRAM memory expansion is specified, it
 * initializes the management of the additional memory banks. Imports and
 * registers the following variables and symbols into the environment:
 * `EVERYCOUNTER`, `EVERYTIMING`, `COLORMAPADDRESS`, `TEXTADDRESS`,
 * `TILESADDRESS`, `USING`, `COPYOFBITMAPADDRESS`, `COPYOFCOLORMAPADDRESS`,
 * `COPYOFTEXTADDRESS`, `COPYOFTILESADDRESS`, `C128ZTIMER`, `C128ZTIMER2`,
 * `IRQVECTOR`, `IRQVECTORREADY`, `PLOTCPE`, `KBDCHAR`, `DATAPTR`,
 * `GEORAMBANKSHADOW`, `GEORAMSWAPSHADOW`, and `GEORAMPAGESHADOW`. Prepares the
 * assembly modules related to variables and the target's startup routine for
 * deployment. Initializes the VDC video chip (80 columns; screen, attribute,
 * and character registers) and the SID audio chip (voices, filters, waveforms,
 * and sound registers). If support for the "10-liner" competition is enabled,
 * it generates the corresponding runtime and subsequently proceeds to
 * re-initialize the variables.
 *
 * @param _environment Pointer to the compilation context/environment, which
 *           contains the target configuration, active options (such as geoRAM
 *           or "10-liner" support), variable/address tables, assembly modules,
 *           code output buffers, and the compiler state.
 */
void target_initialization(Environment *_environment) {

  _environment->program.startingAddress = 0x1c2f;

  int bankCount = 0;
  int *bankIds = NULL;
  int bankSize = 0x4000;

  switch (_environment->ramSize) {
  case 512:
    bankCount = 32;
    break;
  case 1024:
    bankCount = 64;
    break;
  case 2048:
    bankCount = 128;
    break;
  case 4096:
    bankCount = 256;
    break;
  default:
    bankCount = 0;
    break;
  }

  if (bankCount) {
    bankIds = malloc(sizeof(int) * bankCount);

    for (int i = 0; i < bankCount; ++i) {
      bankIds[i] = bankCount - i - 1;
    }

    _environment->compressionForbidden = 1;

    banks_init_extended(_environment, bankIds, bankCount, bankSize);
  }

  variable_import(_environment, "EVERYCOUNTER", VT_WORD, 0);
  variable_global(_environment, "EVERYCOUNTER");
  variable_import(_environment, "EVERYTIMING", VT_WORD, 0);
  variable_global(_environment, "EVERYTIMING");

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

  variable_import(_environment, "C128ZTIMER", VT_WORD, 0);
  variable_global(_environment, "C128ZTIMER");
  variable_import(_environment, "C128ZTIMER2", VT_WORD, 0);
  variable_global(_environment, "C128ZTIMER2");

  variable_import(_environment, "IRQVECTOR", VT_BUFFER, 3);
  variable_global(_environment, "IRQVECTOR");
  variable_import(_environment, "IRQVECTORREADY", VT_BYTE, 0);
  variable_global(_environment, "IRQVECTORREADY");

  variable_import(_environment, "PLOTCPE", VT_BYTE, 0);
  variable_global(_environment, "PLOTCPE");

  variable_import(_environment, "KBDCHAR", VT_BYTE, 0);
  variable_global(_environment, "KBDCHAR");

  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0);
  variable_global(_environment, "DATAPTR");

  variable_import(_environment, "DOJOERROR", VT_BYTE, 0);
  variable_global(_environment, "DOJOERROR");

  variable_import(_environment, "GEORAMBANKSHADOW", VT_BYTE, 0);
  variable_global(_environment, "GEORAMBANKSHADOW");
  variable_import(_environment, "GEORAMSWAPSHADOW", VT_BYTE, 0);
  variable_global(_environment, "GEORAMSWAPSHADOW");
  variable_import(_environment, "GEORAMPAGESHADOW", VT_BYTE, 0);
  variable_global(_environment, "GEORAMPAGESHADOW");

  deploy_preferred(startup, src_hw_c128z_startup_asm);
  deploy_preferred(vdcvars, src_hw_vdcz_vars_asm);

  cpu_init(_environment);

  outline0("CALL C128ZSTARTUP2");
  outline0("CALL PROTOTHREADINIT");

  setup_text_variables(_environment);

  vdcz_initialization(_environment);
  sidz_initialization(_environment);

  outline0("CALL C128ZSTARTUP");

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

  Environment *environment = environment_create();
  target_initialization(environment);
  assert(environment->program.startingAddress = (0x1c01 + 13));
  assert(environment->expansionBanks == NULL);
  assert(environment->compressionForbidden == 0);
  assert(variable_find(environment->variables, "EVERYCOUNTER") != NULL);
  assert(variable_find(environment->variables, "EVERYTIMING") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER2") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "PLOTCPE") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMSWAPSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMPAGESHADOW") != NULL);
  environment_destroy(environment, 1);

  environment = environment_create();
  environment->ramSize = 512;
  target_initialization(environment);
  assert(environment->program.startingAddress = (0x1c01 + 13));
  assert(environment->expansionBanks != NULL);
  Bank *last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 31);
  assert(environment->compressionForbidden == 1);
  assert(variable_find(environment->variables, "EVERYCOUNTER") != NULL);
  assert(variable_find(environment->variables, "EVERYTIMING") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER2") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "PLOTCPE") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMSWAPSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMPAGESHADOW") != NULL);
  environment_destroy(environment, 1);

  environment = environment_create();
  environment->ramSize = 1024;
  target_initialization(environment);
  assert(environment->program.startingAddress = (0x1c01 + 13));
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 63);
  assert(variable_find(environment->variables, "EVERYCOUNTER") != NULL);
  assert(variable_find(environment->variables, "EVERYTIMING") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER2") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "PLOTCPE") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMSWAPSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMPAGESHADOW") != NULL);
  environment_destroy(environment, 1);

  environment = environment_create();
  environment->ramSize = 2048;
  target_initialization(environment);
  assert(environment->program.startingAddress = (0x1c01 + 13));
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 127);
  assert(environment->compressionForbidden == 1);
  assert(variable_find(environment->variables, "EVERYCOUNTER") != NULL);
  assert(variable_find(environment->variables, "EVERYTIMING") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER2") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "PLOTCPE") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMSWAPSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMPAGESHADOW") != NULL);
  environment_destroy(environment, 1);

  environment = environment_create();
  environment->ramSize = 4096;
  target_initialization(environment);
  assert(environment->program.startingAddress = (0x1c01 + 13));
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 255);
  assert(environment->compressionForbidden == 1);
  assert(variable_find(environment->variables, "EVERYCOUNTER") != NULL);
  assert(variable_find(environment->variables, "EVERYTIMING") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER2") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "PLOTCPE") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMSWAPSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMPAGESHADOW") != NULL);
  environment_destroy(environment, 1);

  /////////////

  environment = environment_create();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(environment->program.startingAddress = (0x1c01 + 13));
  assert(environment->expansionBanks == NULL);
  assert(environment->compressionForbidden == 0);
  assert(variable_find(environment->variables, "EVERYCOUNTER") != NULL);
  assert(variable_find(environment->variables, "EVERYTIMING") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER2") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "PLOTCPE") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMSWAPSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMPAGESHADOW") != NULL);
  environment_destroy(environment, 1);

  environment = environment_create();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  environment->ramSize = 512;
  target_initialization(environment);
  assert(environment->program.startingAddress = (0x1c01 + 13));
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 31);
  assert(environment->compressionForbidden == 1);
  assert(variable_find(environment->variables, "EVERYCOUNTER") != NULL);
  assert(variable_find(environment->variables, "EVERYTIMING") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER2") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "PLOTCPE") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMSWAPSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMPAGESHADOW") != NULL);
  environment_destroy(environment, 1);

  environment = environment_create();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  environment->ramSize = 1024;
  target_initialization(environment);
  assert(environment->program.startingAddress = (0x1c01 + 13));
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 63);
  assert(variable_find(environment->variables, "EVERYCOUNTER") != NULL);
  assert(variable_find(environment->variables, "EVERYTIMING") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER2") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "PLOTCPE") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMSWAPSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMPAGESHADOW") != NULL);
  environment_destroy(environment, 1);

  environment = environment_create();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  environment->ramSize = 2048;
  target_initialization(environment);
  assert(environment->program.startingAddress = (0x1c01 + 13));
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 127);
  assert(environment->compressionForbidden == 1);
  assert(variable_find(environment->variables, "EVERYCOUNTER") != NULL);
  assert(variable_find(environment->variables, "EVERYTIMING") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER2") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "PLOTCPE") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMSWAPSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMPAGESHADOW") != NULL);
  environment_destroy(environment, 1);

  environment = environment_create();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  environment->ramSize = 4096;
  target_initialization(environment);
  assert(environment->program.startingAddress = (0x1c01 + 13));
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 255);
  assert(environment->compressionForbidden == 1);
  assert(variable_find(environment->variables, "EVERYCOUNTER") != NULL);
  assert(variable_find(environment->variables, "EVERYTIMING") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER") != NULL);
  assert(variable_find(environment->variables, "C128ZTIMER2") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "PLOTCPE") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMSWAPSHADOW") != NULL);
  assert(variable_find(environment->variables, "GEORAMPAGESHADOW") != NULL);
  environment_destroy(environment, 1);
}

#endif
