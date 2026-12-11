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
 * @brief Target initialization (`vic20`)
 *
 * This function for the `vic20` (Commodore VIC-20) target configures
 * the compilation environment and hardware parameters required to
 * generate executable code for the Commodore VIC-20 system. This
 * includes setting up the 6502 CPU, variables and symbols, assembly
 * modules, audio/video chips, and the dedicated runtime. Enables and
 * configures support for code generation and calling conventions
 * specific to the MOS 6502 microprocessor. Imports and registers the
 * variables `COLORMAPADDRESS`, `TEXTADDRESS`, `DATAPTR`, and
 * `FREE_STRING` within the environment. Prepares the assembly
 * modules—pertaining to target-specific variables and the startup
 * routine—for deployment. Initializes support for the VIC chip
 * (MOS 6560/6561), which handles text/graphics modes, screen memory,
 * colors, square-wave/noise audio, and I/O operations on the VIC-20.
 * If support for the "10-liner" competition is enabled, the
 * corresponding runtime is generated, followed by a re-initialization
 * of the variables.
 *
 * @param _environment Pointer to the compilation context/environment,
 *          which contains the target configuration, support for
 *          "10-liner" programs, variable/address tables, assembly
 *          modules, code output buffers, and the general state of the
 *          compiler.
 */
void target_initialization(Environment *_environment) {

  _environment->program.startingAddress = 0x2000;

  cpu_init(_environment);

  banks_init(_environment);

  _environment->audioConfig.async = 1;

  variable_import(_environment, "COLORMAPADDRESS", VT_ADDRESS, 0x9400);
  variable_global(_environment, "COLORMAPADDRESS");
  variable_import(_environment, "TEXTADDRESS", VT_ADDRESS, 0x1000);
  variable_global(_environment, "TEXTADDRESS");

  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0);
  variable_global(_environment, "DATAPTR");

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

  setup_text_variables(_environment);

  vic1_initialization(_environment);

  deploy_deferred(startup, src_hw_vic20_startup_asm);
  cpu_call(_environment, "VIC20STARTUP");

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
  assert(environment->program.startingAddress == 0x2000);
  assert(environment->expansionBanks == NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  assert(environment->configurationFileName != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(environment->program.startingAddress == 0x2000);
  assert(environment->expansionBanks == NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  assert(environment->configurationFileName != NULL);
  environment_destroy(environment, 1);
}

#endif
