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

  if (_environment->program.startingAddress < 0x2000) {
    CRITICAL_INVALID_PROGRAM_START(_environment->program.startingAddress);
  }

  int size =
      _environment->frameBufferStart - _environment->program.startingAddress;

  if (size < 0) {
    CRITICAL_INVALID_PROGRAM_START(_environment->program.startingAddress);
  }

  cfghead0("FEATURES {");
  cfgline1("STARTADDRESS: default = $%4.4x;",
           _environment->program.startingAddress);
  cfghead0("}");

  cfghead0("SYMBOLS {");
  cfghead0("}");

  cfghead0("MEMORY {");
  cfgline0("ZP:      	start = $0096, size = $007E, type = rw, define = yes;");
  cfgline0("HEADER:  	start = $0000, size = $0006, file = %O;");
  cfgline1("MAIN:     start = %%S,    size = $%4.4x, file = %%O;", size);
  cfgline0("TRAILER:	start = $0000, size = $0006, file = %O;");

  MemoryArea *actual = _environment->memoryAreas;
  while (actual) {
    if (actual->type == MAT_RAM) {
      cfgline3("RAM%3.3x:     file = \"\", start = $%4.4x,     size = $%4.4x;",
               actual->id, (unsigned short)actual->start,
               (unsigned short)(actual->end - actual->start));
    }
    actual = actual->next;
  }

  cfghead0("}");

  cfghead0("FEATURES {");
  cfgline0("CONDES: segment = INIT,");
  cfgline0("   type = constructor,");
  cfgline0("   label = __CONSTRUCTOR_TABLE__,");
  cfgline0("   count = __CONSTRUCTOR_COUNT__;");
  cfgline0("CONDES: segment = RODATA,");
  cfgline0("   type = destructor,");
  cfgline0("   label = __DESTRUCTOR_TABLE__,");
  cfgline0("   count = __DESTRUCTOR_COUNT__;");
  cfgline0("CONDES: type = interruptor,");
  cfgline0("   segment = RODATA,");
  cfgline0("   label = __INTERRUPTOR_TABLE__,");
  cfgline0("count = __INTERRUPTOR_COUNT__;");
  cfghead0("}");

  cfghead0("SEGMENTS {");
  cfgline0("EXEHDR:   load = HEADER,  type = ro;");
  cfgline0(
      "STARTUP:  load = MAIN,     type = ro, define = yes, optional = yes;");
  cfgline0(
      "LOWCODE:  load = MAIN,     type = ro, define = yes, optional = yes;");
  cfgline0(
      "INIT:     load = MAIN,     type = ro,               optional = yes;");
  cfgline0("CODE:     load = MAIN,     type = ro, define = yes;");
  cfgline0("RODATA:   load = MAIN,     type = ro;");
  cfgline0("DATA:     load = MAIN,     type = rw;");
  cfgline0(
      "ZPSAVE:   load = MAIN,     type = bss, define = yes, optional = yes;");
  cfgline0("BSS:      load = MAIN,     type = bss, define = yes;");

  actual = _environment->memoryAreas;
  while (actual) {
    if (actual->type == MAT_RAM) {
      cfgline3("MA%3.3x:  load = RAM%3.3x, type = overwrite,  optional = yes, "
               "start = $%4.4x;",
               actual->id, actual->id, actual->start);
    } else {
      cfgline2("MA%3.3x:  load = MAIN, type = overwrite,  optional = yes, "
               "start = $%4.4x;",
               actual->id, actual->start);
    }
    actual = actual->next;
  }
  cfgline0("HEAP:     load = MAIN,     type = bss, optional = yes; # must sit "
           "just below stack");
  cfgline0("ZEROPAGE: load = ZP,      type = zp;");
  cfgline0("AUTOSTRT: load = TRAILER,	type = ro;");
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
