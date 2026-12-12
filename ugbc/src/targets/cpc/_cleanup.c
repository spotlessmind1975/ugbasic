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
 * @brief Target finalization (`cpc`)
 *
 * This function concludes the assembly code emission phase for the
 * Amstrad CPC 664 target (`cpc`). It receives a pointer to the
 * compilation context, and completes the assembly file in
 * preparation for the assembly, linking, and generation of the
 * binary/image file for the Amstrad CPC. This function completes and
 * emits the routines, tables, and hooks associated with the CPC's
 * hardware subsystems—elements that may have remained open or
 * conditional during the compilation phase: CPC Chipset (Gate Array /
 * CRTC / I/O), where it finalizes video routines (covering
 * graphics/text modes, video addressing, colors/borders, and
 * synchronization/interrupts) and interfaces with the CPC hardware,
 * based on the specific features actually utilized; AY-3-8910,
 * where it finalizes or emits the sound control routines required
 * by the program (managing frequencies for the 3 tone channels,
 * noise, envelopes, volume levels, and writing data to the PSG
 * registers via the designated hardware ports). If the compiled
 * program does not define any multithreaded routines or procedures
 * (managed by the runtime/scheduler), the function emits a small
 * stub code (a minimal routine that returns immediately) for the
 * symbols or hooks expected by the runtime or linker. This prevents
 * linking errors caused by unresolved references.
 *
 * @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */
void target_finalization(Environment *_environment) {

  ay8910_finalization(_environment);
  cpc_finalization(_environment);

  if (!_environment->anyProtothread) {
    outhead0("PROTOTHREADINIT:");
    outline0("RET");
  }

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
  char *expected = "PROTOTHREADINIT:\n"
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
  expected = "PROTOTHREADINIT:\n"
             "\tRET\n"
             "CODEEND:\n";
  obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);
}

#endif
