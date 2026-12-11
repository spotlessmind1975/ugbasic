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
 *  @brief Target initialization (`c64`)
 *
 * This function for the `c64` (Commodore 64) target configures the compilation
 * environment and the target hardware to generate executable code for the
 * Commodore 64 system. It prepares the CPU, memory expansion (if applicable),
 * asynchronous audio, variables and symbols, assembly modules, graphics/sound
 * chips, and the dedicated runtime. Enables and configures support for code
 * generation and the calling conventions required for the MOS 6502 CPU (or the
 * 6510/6502-compatible processor found in the Commodore 64). If a geoRAM memory
 * expansion is specified, it initializes the management of these additional
 * memory banks. Configures the subsystem for asynchronous audio playback and
 * management. Imports and registers the following variables within the
 * environment: `COLORMAPADDRESS`, `TEXTADDRESS`, `DATAPTR`, `GEORAMBANKSHADOW`,
 * and `FREE_STRING`. Prepares the assembly modules—pertaining to variables and
 * the target's startup routine—for deployment. Initializes the **VIC-II**
 * graphics chip (handling video modes, as well as color, screen, and sprite
 * registers) and the SID sound chip (configuring voices, filters, waveforms,
 * and sound registers). If support for the "10-liner" competition is enabled,
 * the corresponding runtime is generated, followed by the re-initialization
 * of variables.
 *
 * @param _environment Pointer to the compilation context/environment,
 *      containing the target configuration, active options (such as geoRAM
 *      or "10-liner" support), variable/address tables, assembly modules,
 *      code emission buffers, and the general state of the compiler.
 */
void target_initialization(Environment *_environment) {

  _environment->program.startingAddress = 0x080e;

  cpu_init(_environment);

  if (_environment->tenLinerRulesEnforced) {
    MEMORY_AREA_DEFINE(MAT_DIRECT, 0xc000, 0xcfff);
  }
  /*MEMORY_AREA_DEFINE( MAT_RAM, 0xe000, 0xff00 );*/

  int bankCount = 0;
  int *bankIds = NULL;
  int bankSize = 0x4000;

  // 512 kB	0–31	$00–$1f
  // 1024 kB	0–63	$00–$3f
  // 2048 kB	0–127	$00–$7f
  // 4096 kB	0–255	$00–$ff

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

  deploy_preferred(vars, src_hw_c64_vars_asm);

  setup_text_variables(_environment);

  deploy_preferred(startup, src_hw_c64_startup_asm);
  cpu_call(_environment, "C64STARTUP");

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

  Environment *environment = test_initialize_environment();
  target_initialization(environment);
  assert(environment->program.startingAddress == 0x080e);
  assert(environment->memoryAreas == NULL);
  assert(environment->expansionBanks == NULL);
  assert(environment->compressionForbidden == 0);
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->ramSize = 512;
  target_initialization(environment);
  assert(environment->program.startingAddress == 0x080e);
  assert(environment->memoryAreas == NULL);
  assert(environment->expansionBanks != NULL);
  Bank *last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 31);
  assert(environment->compressionForbidden == 1);
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->ramSize = 1024;
  target_initialization(environment);
  assert(environment->program.startingAddress == 0x080e);
  assert(environment->memoryAreas == NULL);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 63);
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->ramSize = 2048;
  target_initialization(environment);
  assert(environment->program.startingAddress == 0x080e);
  assert(environment->memoryAreas == NULL);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 127);
  assert(environment->compressionForbidden == 1);
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->ramSize = 4096;
  target_initialization(environment);
  assert(environment->program.startingAddress == 0x080e);
  assert(environment->memoryAreas == NULL);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 255);
  assert(environment->compressionForbidden == 1);
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  /////////////

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(environment->program.startingAddress == 0x080e);
  assert(environment->memoryAreas != NULL);
  assert(environment->expansionBanks == NULL);
  assert(environment->compressionForbidden == 0);
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  environment->ramSize = 512;
  target_initialization(environment);
  assert(environment->program.startingAddress == 0x080e);
  assert(environment->memoryAreas != NULL);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 31);
  assert(environment->compressionForbidden == 1);
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  environment->ramSize = 1024;
  target_initialization(environment);
  assert(environment->program.startingAddress == 0x080e);
  assert(environment->memoryAreas != NULL);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 63);
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  environment->ramSize = 2048;
  target_initialization(environment);
  assert(environment->program.startingAddress == 0x080e);
  assert(environment->memoryAreas != NULL);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 127);
  assert(environment->compressionForbidden == 1);
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  environment->ramSize = 4096;
  target_initialization(environment);
  assert(environment->program.startingAddress == 0x080e);
  assert(environment->memoryAreas != NULL);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 255);
  assert(environment->compressionForbidden == 1);
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "GEORAMBANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);
}

#endif
