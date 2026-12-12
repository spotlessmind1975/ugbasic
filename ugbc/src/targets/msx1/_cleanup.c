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

void target_prepare_finalization(Environment *_environment) {

  if (_environment->deployed.tiles) {

  } else {
    variable_delete(_environment, "TILEX");
    variable_delete(_environment, "TILEY");
    variable_delete(_environment, "TILEX2");
    variable_delete(_environment, "TILET");
    variable_delete(_environment, "TILEW");
    variable_delete(_environment, "TILEH");
    variable_delete(_environment, "TILEW2");
    variable_delete(_environment, "TILEH2");
    variable_delete(_environment, "TILEA");
    variable_delete(_environment, "TILEO");
  }

  if (_environment->deployed.blitimage) {

  } else {
    variable_delete(_environment, "BLITIMAGEBLITTINGADDR");
    variable_delete(_environment, "BLITTMPPTR");
    variable_delete(_environment, "BLITTMPPTR2");
  }

  if (_environment->deployed.sliceimageextract) {

  } else {
    variable_delete(_environment, "SLICEX");
    variable_delete(_environment, "SLICEY");
    variable_delete(_environment, "SLICEDTARGET");
  }
}

/**
 * @brief Target finalization (`msx1`)
 *
 * This function concludes the assembly code generation phase for the
 * MSX target (`msx1`). It receives a pointer to the compilation context,
 * and completes the assembly file in preparation for the assembly,
 * linking, and generation of the ROM/executable for the MSX1.
 * It completes and emits routines, tables, and hooks associated with
 * these two primary chips—elements that may have been left open or
 * conditional during the compilation process: TMS9918, where it finalizes
 * graphics and VRAM access routines (VRAM read/write operations, table
 * configuration, sprite management, video modes, and interrupt-related
 * routines based on the specific features utilized by the program);
 * AY-3-8910, where it concludes or emits sound control routines (channel
 * frequencies, noise, envelopes, volume levels, and PSG register
 * write operations) as required by the code. Only the components actually
 * needed are emitted, in order to minimize the size of the resulting
 * binary. It writes an epilogue/initialization block that copies the
 * initial values ​​of variables stored in the ROM cartridge to the working
 * RAM, before the actual program execution begins. This ensures that
 * mutable variables hold the expected values, even when the code is
 * running from non-writable ROM. If the program does not use
 * multithreaded routines (or tasks/threads managed by the runtime),
 * the function emits a small stub (a minimal routine that returns
 * immediately) for symbols or hooks expected by the runtime or
 * linker, thereby preventing linking errors caused by undefined symbols.
 *
 *  @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */
void target_finalization(Environment *_environment) {

  tms9918_finalization(_environment);
  ay8910_finalization(_environment);

  outhead0("section data_user");
  outhead0("LASTVAR: db $00");
  outhead0("section code_user");

  if (!_environment->anyProtothread) {
    outhead0("PROTOTHREADINIT:");
    outline0("RET");
  }

  outhead0("VARINIT2:");
  outline0("LD HL, CODEEND");
  outline0("LD DE, $C000");
  outline0("LD BC, LASTVAR - $C000");
  outline0("LDIR");
  outline0("RET");
  outhead0("CODEEND:");
}

void target_analysis(Environment *_environment) {}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_target_finalization() {

  Environment *environment = test_initialize_environment();
  target_initialization(environment);
  target_finalization(environment);
  char *expected = "section data_user\n"
                   "LASTVAR: db $00\n"
                   "section code_user\n"
                   "PROTOTHREADINIT:\n"
                   "\tRET\n"
                   "VARINIT2:\n"
                   "\tLD HL, CODEEND\n"
                   "\tLD DE, $C000\n"
                   "\tLD BC, LASTVAR - $C000\n"
                   "\tLDIR\n"
                   "\tRET\n"
                   "CODEEND:\n";
  char *obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  environment->vestigialConfig.palettePreserve = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  target_finalization(environment);
  expected = "section data_user\n"
             "LASTVAR: db $00\n"
             "section code_user\n"
             "PROTOTHREADINIT:\n"
             "\tRET\n"
             "VARINIT2:\n"
             "\tLD HL, CODEEND\n"
             "\tLD DE, $C000\n"
             "\tLD BC, LASTVAR - $C000\n"
             "\tLDIR\n"
             "\tRET\n"
             "CODEEND:\n";
  obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);
}

#endif
