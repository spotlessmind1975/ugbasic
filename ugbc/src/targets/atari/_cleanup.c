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

/**
 * @brief Target finalization (`atari`/`atarixl`)
 *
 * This function concludes the assembly code generation phase
 * for Atari 8-bit targets (`atari` for 400/800 models and
 * `atarixl` for XL/XE/XEGS models). It receives a pointer to the
 * compilation context and finalizes the assembly output
 * file—intended for 6502-compatible assemblers such cc65,
 * depending on the compiler configuration—prior to the assembly
 * and linking stages. It emits or refines hardware support routines
 * associated with the two custom chips in the Atari 8-bit
 * architecture: GTIA (within the `ANTIC`/`GTIA` stack) handles
 * player/missile graphics, priorities, collisions, and special
 * graphics modes; POKEY manages 4-channel audio, sound/noise
 * generation, keyboard/paddle input, and timers/interrupts.
 * Only the necessary portions are included or completed—specifically
 * those that were left pending during the instruction compilation
 * phase. Moreover, it generates and incorporates symbols, equations
 * (`EQU`), and conditional assembly directives based on the program's
 * state and the options active within `_environment` (e.g.,
 * memory configuration flags, XL/XE extensions, or the
 * inclusion/exclusion of specific features, thereby preventing
 * dead code or address conflicts). This step involves writing
 * the conclusion of the assembly file and the directives required
 * to produce an executable format compatible with the Atari
 * platform (such as DOS `.xex` binary headers/segments with
 * start/initialization addresses, and the closing of sections
 * and final symbols as required by the build tool).
 *
 * @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */
void target_finalization(Environment *_environment) {

  gtia_finalization(_environment);
  pokey_finalization(_environment);

  deploy(vars2, src_hw_atari_vars2_asm);

  outhead0("MAINEND:");

  outhead0(".SEGMENT \"EXEHDR\"");
  outhead0(".word   $FFFF");
  // MemoryArea * actual = _environment->memoryAreas;
  // while( actual ) {
  //     if ( actual->type == MAT_DIRECT ) {
  //         outhead1(".SEGMENT \"RAM%3.3xSTAGING\"", actual->id );
  //         outhead1(".word   MA%3.3xSTAGESTART", actual->id );
  //         outhead1(".word   MA%3.3xSTAGEEND - 1", actual->id );
  //     }
  //     actual = actual->next;
  // }

  outhead0(".segment \"AUTOSTRT\"");
  outhead0(".word   RUNAD");
  outhead0(".word   RUNAD+1");
  outhead0(".word   CODESTART");
}

void target_analysis(Environment *_environment) {}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

#if defined(__atari__)

int test_target_finalization() {

  Environment *environment = test_initialize_environment();
  target_initialization(environment);
  target_finalization(environment);
  char *expected = ".segment \"CODE\"\n"
                   "MAINEND:\n"
                   ".endproc\n"
                   ".SEGMENT \"EXEHDR\"\n"
                   ".word   $FFFF\n"
                   ".word   MAINENTRY\n"
                   ".word   MAINENTRY::MAINEND - 1\n"
                   ".segment \"AUTOSTRT\"\n"
                   ".word   $02E0\n"
                   ".word   $02E1\n"
                   ".word   MAINENTRY";
  char *obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);

  /////////////////////////////

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  environment->vestigialConfig.palettePreserve = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  target_finalization(environment);
  expected = ".segment \"CODE\"\n"
             "MAINEND:\n"
             ".endproc\n"
             ".SEGMENT \"EXEHDR\"\n"
             ".word   $FFFF\n"
             ".word   MAINENTRY\n"
             ".word   MAINENTRY::MAINEND - 1\n"
             ".segment \"AUTOSTRT\"\n"
             ".word   $02E0\n"
             ".word   $02E1\n"
             ".word   MAINENTRY";
  obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);
}

#endif

#if defined(__atarixl__)

int test_target_finalization() {

  Environment *environment = test_initialize_environment();
  target_initialization(environment);
  target_finalization(environment);
  char *expected = ".segment \"CODE\"\n"
                   "MAINEND:\n"
                   ".endproc\n"
                   ".SEGMENT \"EXEHDR\"\n"
                   ".word   $FFFF\n"
                   ".word   MAINENTRY\n"
                   ".word   MAINENTRY::MAINEND - 1\n"
                   ".segment \"AUTOSTRT\"\n"
                   ".word   $02E0\n"
                   ".word   $02E1\n"
                   ".word   MAINENTRY";
  char *obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  environment->vestigialConfig.palettePreserve = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  target_finalization(environment);
  expected = ".segment \"CODE\"\n"
             "MAINEND:\n"
             ".endproc\n"
             ".SEGMENT \"EXEHDR\"\n"
             ".word   $FFFF\n"
             ".word   MAINENTRY\n"
             ".word   MAINENTRY::MAINEND - 1\n"
             ".segment \"AUTOSTRT\"\n"
             ".word   $02E0\n"
             ".word   $02E1\n"
             ".word   MAINENTRY";
  obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);
}

#endif

#endif
