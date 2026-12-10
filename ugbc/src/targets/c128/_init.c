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
 * @brief Target initialization (`c128`)
 *
 * The function for the `c128` (Commodore 128 with CPU 8502) target configures
 * the compilation environment and the target hardware to generate executable
 * code for the Commodore 128 system. It prepares the CPU, memory expansion,
 * asynchronous audio, symbols/variables, assembly modules, graphics/sound
 * chips, and the dedicated runtime. Enables and configures support for code
 * generation and conventions specific to the MOS 8501 CPU (aligned with
 * support for the 6502 CPU). If a geoRAM memory expansion is specified, it
 * initializes the management of the additional memory banks. Configures the
 * audio subsystem for asynchronous playback/management. Imports and registers
 * the variables `DLOADERROR`, `COLORMAPADDRESS`, `TEXTADDRESS`, `DATAPTR`,
 * `GEORAMBANKSHADOW`, and `FREE_STRING` within the environment. Prepares the
 * assembly modules—related to variables and the target's startup routine—for
 * deployment. Initializes the VIC-II graphics chip (video modes, color/screen
 * /sprite registers) and the SID sound chip (voices, filters, waveforms, and
 * sound registers). If support for the 10-liner competition is enabled, the
 * corresponding runtime is generated, followed by the reinitialization of
 * variables.
 *
 * @param _environment Pointer to the compilation context/environment, which
 *      contains target options, memory expansion configuration (such as
 *      geoRAM), "10-liner" support, variable/symbol tables, assembly modules,
 *      output buffers, and the general state of the compiler.
 */
void target_initialization(Environment *_environment) {

  _environment->program.startingAddress = (0x1c01 + 13);

  cpu_init(_environment);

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

  _environment->audioConfig.async = 1;

  if (_environment->tenLinerRulesEnforced) {
    Variable *source = variable_retrieve(_environment, "SHELL_SOURCE");
    if (_environment->memoryAreas) {
      memory_area_assign(_environment->memoryAreas, source);
    }
  }

  variable_import(_environment, "DLOADERROR", VT_BYTE, 0);
  variable_global(_environment, "DLOADERROR");

  variable_import(_environment, "COLORMAPADDRESS", VT_ADDRESS, 0xd800);
  variable_global(_environment, "COLORMAPADDRESS");
  variable_import(_environment, "TEXTADDRESS", VT_ADDRESS, 0x8400);
  variable_global(_environment, "TEXTADDRESS");
  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0);
  variable_global(_environment, "DATAPTR");

  variable_import(_environment, "GEORAMBANKSHADOW", VT_BYTE, 0);
  variable_global(_environment, "GEORAMBANKSHADOW");

  variable_import(_environment, "FREE_STRING", VT_WORD, DSTRING_DEFAULT_SPACE);
  variable_global(_environment, "FREE_STRING");

  if (!_environment->configurationFileName) {
    char configurationFileName[MAX_TEMPORARY_STORAGE];
    sprintf(configurationFileName, "%s.cfg",
            get_temporary_filename(_environment));
    _environment->configurationFileName = strdup(configurationFileName);
  }

  _environment->configurationFile =
      fopen(_environment->configurationFileName, "wt");

  if (!_environment->configurationFile) {
    fprintf(stderr, "Unable to open configuration file: %s\n",
            _environment->configurationFileName
                ? _environment->configurationFileName
                : "(temporary)");
    exit(EXIT_FAILURE);
  }

  outhead0("CODESTART:");
  deploy_preferred(vars, src_hw_c128_vars_asm);
  deploy_preferred(startup, src_hw_c128_startup_asm);

  setup_text_variables(_environment);

  cpu_call(_environment, "C128STARTUP");

  vic2_initialization(_environment);
  sid_initialization(_environment);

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
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "DLOADERROR") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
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
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "DLOADERROR") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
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
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "DLOADERROR") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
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
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "DLOADERROR") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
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
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "DLOADERROR") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  /////////////

  environment = environment_create();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(environment->program.startingAddress = (0x1c01 + 13));
  assert(environment->expansionBanks == NULL);
  assert(environment->compressionForbidden == 0);
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "DLOADERROR") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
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
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "DLOADERROR") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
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
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "DLOADERROR") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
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
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "DLOADERROR") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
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
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "DLOADERROR") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);
}

#endif
