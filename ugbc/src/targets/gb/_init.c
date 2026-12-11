/*****************************************************************************
 * ugBASIC - an isomorphic BASIC language compiler for retrocomputers        *
 *****************************************************************************
 * Copyright 2021-2024 Marco Spedaletti (asimov@mclink.it)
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
 * @brief  Target initialization (`gb`)
 *
 * This function for the `gb` (Nintendo Game Boy) target configures the
 * compilation environment and reference parameters required to generate
 * executable code for the Game Boy handheld console. It prepares the
 * CPU, asynchronous audio, variables, symbols, and assembly modules.
 * Enables and configures support for code generation and calling conventions
 * for the SM83 CPU (the 8-bit core—derived from the Z80/8080—used in
 * the Game Boy). Sets up the subsystem for managing and playing audio
 * in an asynchronous mode. Imports and registers the following variables
 * into the environment: `TIMERRUNNING`, `TIMERSTATUS`, `TIMERCOUNTER`,
 * `TIMERINIT`, `TIMERADDRESS`, `USING`, `JOYSTICK0`, `DATAPTR`, and
 * `DOJOERROR`. Prepares the assembly modules—pertaining to target
 * variables and the startup routine—for deployment.
 *
 * @param _environment Pointer to the compilation context/environment,
 *          containing target configuration, audio/timer options,
 *          variable/address tables, assembly modules, code output
 *          buffers, and the general state of the compiler.
 */
void target_initialization(Environment *_environment) {

  banks_init(_environment);

  _environment->audioConfig.async = 1;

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
  variable_import(_environment, "USING", VT_BYTE, 0);

  variable_import(_environment, "JOYSTICK0", VT_BYTE, 0);
  variable_global(_environment, "JOYSTICK0");

  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0);
  variable_global(_environment, "DATAPTR");

  variable_import(_environment, "DOJOERROR", VT_BYTE, 0);
  variable_global(_environment, "DOJOERROR");

  outline0("CALL VARINIT2");
  outline0("CALL PROTOTHREADINIT");

  cpu_init(_environment);

  deploy_preferred(gbvars, src_hw_gb_vars_asm);
  deploy_preferred(startup, src_hw_gb_startup_asm);

  outline0("CALL GBSTARTUP");

  setup_text_variables(_environment);

  gb_initialization(_environment);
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
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "JOYSTICK0") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  environment_destroy(environment, 1);

  ////////////////////////////////

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(environment->audioConfig.async == 1);
  assert(environment->expansionBanks == NULL);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "JOYSTICK0") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  environment_destroy(environment, 1);
}

#endif
