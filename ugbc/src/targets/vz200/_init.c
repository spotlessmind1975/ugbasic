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
 * @brief Target initialization (`vz200`) [incomplete]
 *
 * This function for the `vz200` (VG-5000) target
 * configures the compilation environment and hardware parameters
 * required to generate executable code for the VG-5000.
 *
 * @param _environment Pointer to the compilation context/environment,
 *          which contains the target configuration, stack size,
 *          expansion bank options, support for "10-liners,"
 *          variable/address tables, assembly modules, code output
 *          buffers, and the general state of the compiler.
 */
void target_initialization(Environment *_environment) {

  _environment->program.startingAddress = 0x7b00;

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

  variable_import(_environment, "COLORMAPADDRESS", VT_ADDRESS, 0x7000);
  variable_global(_environment, "COLORMAPADDRESS");
  variable_import(_environment, "TEXTADDRESS", VT_ADDRESS, 0x7000);
  variable_global(_environment, "TEXTADDRESS");
  variable_import(_environment, "TILESADDRESS", VT_ADDRESS, 0x7000);
  variable_global(_environment, "TILESADDRESS");
  variable_import(_environment, "USING", VT_BYTE, 0);

  variable_import(_environment, "COPYOFBITMAPADDRESS", VT_ADDRESS, 0x7000);
  variable_global(_environment, "COPYOFBITMAPADDRESS");
  variable_import(_environment, "COPYOFCOLORMAPADDRESS", VT_ADDRESS, 0x7000);
  variable_global(_environment, "COPYOFCOLORMAPADDRESS");
  variable_import(_environment, "COPYOFTEXTADDRESS", VT_ADDRESS, 0x7000);
  variable_global(_environment, "COPYOFTEXTADDRESS");
  variable_import(_environment, "COPYOFTILESADDRESS", VT_ADDRESS, 0x7000);
  variable_global(_environment, "COPYOFTILESADDRESS");

  variable_import(_environment, "VZ200TIMER", VT_WORD, 0);
  variable_global(_environment, "VZ200TIMER");

  variable_import(_environment, "IRQVECTOR", VT_BUFFER, 3);
  variable_global(_environment, "IRQVECTOR");
  variable_import(_environment, "IRQVECTORREADY", VT_BYTE, 0);
  variable_global(_environment, "IRQVECTORREADY");

  variable_import(_environment, "KBDCHAR", VT_BYTE, 0);
  variable_global(_environment, "KBDCHAR");

  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0);
  variable_global(_environment, "DATAPTR");

  variable_import(_environment, "CLINEX", VT_BYTE, 0);
  variable_global(_environment, "CLINEX");

  variable_import(_environment, "CLINEY", VT_BYTE, 0);
  variable_global(_environment, "CLINEY");

  variable_import(_environment, "PLOTCPE", VT_BYTE, 0);
  variable_global(_environment, "PLOTCPE");

  variable_import(_environment, "DOJOERROR", VT_BYTE, 0);
  variable_global(_environment, "DOJOERROR");

  // outhead0("CODESTART:")

  cpu_init(_environment);
  _environment->stackStartAddress = 0xfe92;
  _environment->stackSize = 256;

  setup_text_variables(_environment);

  c6847z_initialization(_environment);

  outline0("CALL VZ200STARTUP");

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
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  environment_destroy(environment, 1);
}

#endif
