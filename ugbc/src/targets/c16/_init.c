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
 * @brief  Target initialization (`c16`)
 *
 * The function for the `c16` (Commodore 16) target configures the compilation
 * environment and the target hardware for generating executable code for the
 * Commodore 16 system, preparing the CPU, variables/symbols, assembly modules,
 * audio/video chips, and the dedicated runtime. Enables and configures support
 * for code generation and conventions specific to the MOS 7501 CPU (aligned
 * with support for the 6502 CPU). Imports and registers the variables
 * `COLORMAPADDRESS`, `TEXTADDRESS`, `DATAPTR`, and `FREE_STRING` within the
 * environment. Prepares the assembly modules—related to variables and the
 * target's startup routine—for deployment. Initializes the TED chip, which, on
 * the Commodore 16, handles graphics/text, colors, two-channel audio, and
 * timers. If support for the "10-liner" competition is enabled, it generates
 * the corresponding runtime and subsequently proceeds to reinitialize the
 * variables.
 *
 * @param _environment Pointer to the compilation context/environment,
 *     containing the target configuration, active options (such as support for
 *     "10-liners"), variable/address tables, assembly modules, code
 *     output buffers, and the general state of the compiler.
 *
 */
void target_initialization(Environment *_environment) {

  _environment->program.startingAddress = 0x1001;

  cpu_init(_environment);

  banks_init(_environment);

  _environment->audioConfig.async = 1;

  variable_import(_environment, "COLORMAPADDRESS", VT_ADDRESS, 0x5800);
  variable_global(_environment, "COLORMAPADDRESS");
  variable_import(_environment, "TEXTADDRESS", VT_ADDRESS, 0x5c00);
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

  deploy_preferred(vars, src_hw_c16_vars_asm);
  deploy_preferred(vars2, src_hw_c16_vars2_asm);
  deploy_deferred(startup, src_hw_c16_startup_asm);

  outhead0("CODESTART2:");
  cpu_call(_environment, "C16STARTUP");

  setup_text_variables(_environment);

  ted_initialization(_environment);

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
  assert(environment->program.startingAddress = 0x1001);
  assert(environment->expansionBanks == NULL);
  assert(environment->compressionForbidden == 0);
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(environment->program.startingAddress = 0x1001);
  assert(environment->expansionBanks == NULL);
  assert(environment->compressionForbidden == 0);
  assert(environment->audioConfig.async == 1);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "FREE_STRING") != NULL);
  environment_destroy(environment, 1);
}

#endif
