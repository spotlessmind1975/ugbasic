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
 * @brief Target initialization (`pccga`)
 *
 * This function for the `pccga` target (IBM PC DOS with a CGA graphics
 * card) configures the compilation environment and the target hardware
 * to generate executable code for DOS-based, IBM PC-compatible systems
 * equipped with a CGA video adapter. It prepares the 8086 CPU, variables
 * and symbols, startup assembly modules, the CGA graphics controller,
 * and the dedicated runtime. Enables and configures support for code
 * generation and conventions specific to the Intel 8086 processor
 * (including memory segmentation, registers, and target-specific code
 * emission rules). Imports and registers the following variables within
 * the environment: `COLORMAPADDRESS`, `TEXTADDRESS`, `TILESADDRESS`,
 * `USING`, `COPYOFBITMAPADDRESS`, `COPYOFCOLORMAPADDRESS`,
 * `COPYOFTEXTADDRESS`, `COPYOFTILESADDRESS`, `PCCGATIMER`, `IRQVECTOR`,
 * `IRQVECTORREADY`, `DATAPTR`, and `DOJOERROR`. Prepares the assembly
 * modules associated with the target's startup routine for deployment.
 * Initializes support for the CGA (Color Graphics Adapter) video
 * controller, configuring the video mode, screen/attribute memory, and
 * the corresponding registers and states. If support for the "10-liner"
 * competition is enabled, it generates the corresponding runtime and
 * subsequently re-initializes the variables.
 *
 * @param _environment Pointer to the compilation context/environment,
 *          containing the target configuration, support for "10-liner"
 *          programs, variable/address tables, assembly modules, code
 *          output buffers, and the general state of the compiler.
 */
void target_initialization(Environment *_environment) {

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

  variable_import(_environment, "PCCGATIMER", VT_WORD, 0);
  variable_global(_environment, "PCCGATIMER");

  variable_import(_environment, "IRQVECTOR", VT_BUFFER, 3);
  variable_global(_environment, "IRQVECTOR");
  variable_import(_environment, "IRQVECTORREADY", VT_BYTE, 0);
  variable_global(_environment, "IRQVECTORREADY");

  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0);
  variable_global(_environment, "DATAPTR");

  variable_import(_environment, "DOJOERROR", VT_BYTE, 0);
  variable_global(_environment, "DOJOERROR");

  deploy_preferred(startup, src_hw_pccga_startup_asm);
  // deploy_preferred( startup2, src_hw_pccga_startup2_asm);

  outhead0("CODESTART:");

  cpu_init(_environment);

  outline0("CALL PROTOTHREADINIT");

  setup_text_variables(_environment);

  cga_initialization(_environment);

  outline0("CALL PCCGASTARTUP");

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
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "PCCGATIMER") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "PCCGATIMER") != NULL);
  assert(variable_find(environment->variables, "IRQVECTOR") != NULL);
  assert(variable_find(environment->variables, "IRQVECTORREADY") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  environment_destroy(environment, 1);
}

#endif
