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

/**
 * @brief Emit tail of linker's configuration file lines
 *
 * This function emit the header of linker's configuration file.
 *
 * @param _environment Current calling environment
 */
void target_linker_setup(Environment *_environment) {

  cfghead0("FEATURES {");
  cfgline0("STARTADDRESS: default = $11FF;");
  cfghead0("}");

  cfghead0("MEMORY {");
  cfgline0("ZP:    start = $0000, size = $0100, type = rw;");
  cfgline0("RAM0:  start = $0400, size = $0C00, type = rw;");
  cfgline0("MAIN:  start = $11FF, size = $5E01, type = rw, fill = yes, fillVal "
           "= $00;");
  cfghead0("}");

  cfghead0("SEGMENTS {");
  cfgline0("ZEROPAGE: load = ZP,   type = zp,  optional = yes;");
  cfgline0("BASIC:    load = MAIN,  type = rw,  optional = no ;");
  cfgline0("DATA:     load = MAIN,  type = rw,  optional = yes;");
  cfgline0("BSS:      load = MAIN,  type = bss, optional = yes;");
  cfgline0("UDCCHAR:  load = MAIN, type = overwrite,  optional = yes, start = "
           "$1800;");
  cfgline1("CODE:     load = MAIN,  type = overwrite,  optional = yes, start = "
           "$%4.4x;",
           _environment->program.startingAddress);
  cfghead0("}");
}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_target_linker_setup() {

  printf("-----------------------------\n");

  {
    Environment *environment = test_initialize_environment();
    environment->configurationFile = tmpfile();
    target_initialization(environment);
    target_linker_setup(environment);
    assert(environment->configurationFileName != NULL);
    assert(environment->configurationFile != NULL);
    environment_destroy(environment, 1);
  }

  {
    Environment *environment = test_initialize_environment();
    environment->configurationFile = tmpfile();
    environment->tenLinerRulesEnforced = 1;
    environment->vestigialConfig.palettePreserve = 1;
    variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
    environment->configurationFile = tmpfile();
    target_initialization(environment);
    target_linker_setup(environment);
    assert(environment->configurationFileName != NULL);
    assert(environment->configurationFile != NULL);
    environment_destroy(environment, 1);
  }
}

#endif
