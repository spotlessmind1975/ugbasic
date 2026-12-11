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
#include <libgen.h>

extern char OUTPUT_FILE_TYPE_AS_STRING[][16];

/**
 * @brief  Target initialization (`coleco`)
 *
 * This function for the `coleco` (ColecoVision) target configures
 * the compilation environment and the target hardware to generate
 * executable code for the ColecoVision console. It prepares the CPU,
 * stack, variables, symbols, assembly modules, video/audio chips,
 * memory exhaustion monitoring, and the dedicated runtime.
 * Enables and configures support for code generation and conventions
 * specific to the Zilog Z80 CPU, including the setup of the stack size.
 * Imports and registers the following variables within the environment:
 * `USING`, `COPYOFBITMAPADDRESS`, `COPYOFCOLORMAPADDRESS`,
 * `COPYOFTEXTADDRESS`, `COPYOFTILESADDRESS`, `COLECOTIMER`, `DATAPTR`,
 * and `DOJOERROR`. Prepares the assembly modules—related to variables and
 * the target's startup routine—for deployment. Initializes the TMS9918
 * video chip (handling graphics/text modes, VRAM tables, colors, and
 * sprites) and the SN76489 sound chip (managing tone/noise channels
 * and envelopes). If support for the "10-liner" competition is enabled,
 * it generates the corresponding runtime and subsequently re-initializes
 * the variables. Generates a runtime check that halts execution if
 * available memory is exhausted.
 *
 * @param _environment Pointer to the compilation context/environment,
 *          containing the target configuration, stack size, active
 *          options (such as "10-liner" support), variable/address
 *          tables, assembly modules, code output buffers, and the
 *          general state of the compiler.
 */
void target_initialization(Environment *_environment) {

  _environment->audioConfig.async = 1;

  variable_import(_environment, "USING", VT_BYTE, 0);

  variable_import(_environment, "COPYOFBITMAPADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COPYOFBITMAPADDRESS");
  variable_import(_environment, "COPYOFCOLORMAPADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COPYOFCOLORMAPADDRESS");
  variable_import(_environment, "COPYOFTEXTADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COPYOFTEXTADDRESS");
  variable_import(_environment, "COPYOFTILESADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COPYOFTILESADDRESS");

  variable_import(_environment, "COLECOTIMER", VT_WORD, 0);
  variable_global(_environment, "COLECOTIMER");

  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0);
  variable_global(_environment, "DATAPTR");

  variable_import(_environment, "DOJOERROR", VT_BYTE, 0);
  variable_global(_environment, "DOJOERROR");

  deploy_preferred(startup, src_hw_coleco_startup_asm);
  deploy_preferred(startup2, src_hw_coleco_startup2_asm);

  outhead0("CODESTART:");
  outline0("LD SP, $73b8");

  outline0("CALL VARINIT2");
  outline0("CALL COLECOSTARTUP2");

  cpu_init(_environment);
  _environment->program.startingAddress = 0x73b8;
  _environment->stackSize = 128;

  setup_text_variables(_environment);

  outline0("CALL $1f7f");

  tms9918_initialization(_environment);
  sn76489z_initialization(_environment);

  cpu_compare_and_branch_8bit_const(_environment, "LASTVAR", 0x42,
                                    "CODESTARTRUN", 1);

  outline0("CALL OOMHALT");

  outhead0("CODESTARTRUN:");
  outline0("CALL COLECOSTARTUP");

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
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "COLECOTIMER") != NULL);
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
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "COLECOTIMER") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  environment_destroy(environment, 1);
}

#endif
