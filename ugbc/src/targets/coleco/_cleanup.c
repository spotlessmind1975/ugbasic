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

void target_prepare_finalization(Environment *_environment) {

  if (_environment->deployed.timer) {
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
  }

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
 * @brief Target finalization (`coleco`)
 *
 * This function concludes the assembly code generation phase for the
 * ColecoVision target. It completes and emits the routines, tables,
 * and hooks associated with these two hardware chips—elements that may
 * have remained open or conditional throughout the compilation process:
 * TMS9918, where it finalizes video/VDP management routines such as
 * VRAM writes, table configuration, sprite handling, graphics mode setup,
 * or vertical interrupt management) based on the specific features
 * utilized by the program; SN76489, where it concludes or emits the
 * sound control routines (handling frequencies, attenuation/envelopes,
 * the noise channel, and general audio management) required by the
 * program. The code's epilogue includes the logic for data initialization
 * at startup: it verifies that the available RAM area (within the
 * constraints of the ColecoVision’s 1 KB system RAM limit and the
 * allocated space) is sufficient to hold the initialized variables
 * stored in the ROM cartridge. If there is enough RAM, it executes a
 * copy routine that transfers the initial values ​​of the variables
 * from the ROM to the working RAM before the program begins
 * execution.
 *
 * @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */
void target_finalization(Environment *_environment) {

  tms9918_finalization(_environment);
  sn76489z_finalization(_environment);

  outhead0("section data_user");
  outhead0("LASTVAR: db $42");
  outhead0("section code_user");

  outhead0("VARINIT2:");

  outhead0("if (LASTVAR) < ( 1024 - 128 )");
  outline0("LD HL, CODEEND");
  outline0("LD DE, $7030");
  outline0("LD BC, LASTVAR - $7030 + 1");
  outline0("LDIR");
  outhead0("endif");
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
                   "LASTVAR: db $42\n"
                   "section code_user\n"
                   "VARINIT2:\n"
                   "if (LASTVAR) < ( 1024 - 128 )\n"
                   "\tLD HL, CODEEND\n"
                   "\tLD DE, $7030\n"
                   "\tLD BC, LASTVAR - $7030 + 1\n"
                   "\tLDIR\n"
                   "endif\n"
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
             "LASTVAR: db $42\n"
             "section code_user\n"
             "VARINIT2:\n"
             "if (LASTVAR) < ( 1024 - 128 )\n"
             "\tLD HL, CODEEND\n"
             "\tLD DE, $7030\n"
             "\tLD BC, LASTVAR - $7030 + 1\n"
             "\tLDIR\n"
             "endif\n"
             "\tRET\n"
             "CODEEND:\n";
  obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);
}

#endif
