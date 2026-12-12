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

void target_prepare_finalization(Environment *_environment) {}

/**
 * @brief Target finalization (`pc128op`)
 *
 * This function concludes the assembly code generation phase for the
 * Olivetti Prodest PC128 target (`pc128op`). It receives a pointer to
 * the compilation context, and completes the assembly file in
 * preparation for the assembly, linking, and binary/executable
 * generation stages for the PC128. It completes and emits the routines,
 * tables, and hooks associated with these two hardware chips—elements
 * that may have been left open or conditional during the compilation
 * process: EF936x, where it finalizes graphics routines (handling
 * bitmaps and color planes, video addressing, display modes,
 * cursor management, and support tables) based on the specific
 * features actually utilized; SN76489, where it concludes or emits
 * sound-control routines (managing channel frequencies,
 * attenuation/envelopes, the noise channel, and PSG register
 * operations) as required by the program. It embeds
 * an assembly block containing symbols, constants, and definitions
 * that are conditional upon the presence of specific features or
 * options active (e.g., graphics, audio, input, or runtime structures).
 * This allows the assembler to include or exclude elements in a
 * manner consistent with what the program actually utilizes. If the
 * program has employed `DATA` instructions, the function generates a
 * brief epilogue to ensure the initial data can be correctly accessed;
 * it properly positions or links the start of the `DATA`
 * structure/table relative to the code flow, preventing execution
 * from encroaching upon the data and ensuring that read routines can
 * locate the exact beginning of the values. If no audio support is
 * present or in use, a small stub (a minimal empty routine) is added
 * for any audio-related symbols or hooks expected by the runtime or
 * linker, thereby preventing linking errors.
 *
 * @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */
void target_finalization(Environment *_environment) {

  ef936x_finalization(_environment);
  sn76489m_finalization(_environment);

  deploy(vars2, src_hw_pc128op_vars2_asm);

  if (!_environment->deployed.pc128audio) {
    cpu_label(_environment, "PC128OPAUDIOSTARTUP");
    outline0("RTS");
  }

  if (_environment->dataSegment) {
    outhead0("DATAPREPARATION");
    outline0("LDD #DATAFIRSTSEGMENT");
    outline0("STD DATAPTR");
    outline0("RTS");
  }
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
  char *expected = "DATAPREPARATION\n"
                   "\tLDD #DATAFIRSTSEGMENT\n"
                   "\tSTD DATAPTR\n"
                   "\tRTS\n";
  char *obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) == NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  target_initialization(environment);
  environment->dataSegment = malloc(sizeof(DataSegment));
  target_finalization(environment);
  expected = "DATAPREPARATION\n"
             "\tLDD #DATAFIRSTSEGMENT\n"
             "\tSTD DATAPTR\n"
             "\tRTS\n";
  obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  target_initialization(environment);
  target_finalization(environment);
  expected = "PC128OPAUDIOSTARTUP\n"
             "\tRTS\n";
  obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  target_initialization(environment);
  environment->deployed.pc128audio = 1;
  target_finalization(environment);
  expected = "PC128OPAUDIOSTARTUP\n"
             "\tRTS\n";
  obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) == NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  environment->vestigialConfig.palettePreserve = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  target_finalization(environment);
  expected = "DATAPREPARATION\n"
             "\tLDD #DATAFIRSTSEGMENT\n"
             "\tSTD DATAPTR\n"
             "\tRTS\n";
  obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) == NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  environment->vestigialConfig.palettePreserve = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  environment->dataSegment = malloc(sizeof(DataSegment));
  target_finalization(environment);
  expected = "DATAPREPARATION\n"
             "\tLDD #DATAFIRSTSEGMENT\n"
             "\tSTD DATAPTR\n"
             "\tRTS\n";
  obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  environment->vestigialConfig.palettePreserve = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  target_finalization(environment);
  expected = "PC128OPAUDIOSTARTUP\n"
             "\tRTS\n";
  obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  environment->vestigialConfig.palettePreserve = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  environment->deployed.pc128audio = 1;
  target_finalization(environment);
  expected = "PC128OPAUDIOSTARTUP\n"
             "\tRTS\n";
  obtained = test_get_output_buffer(environment);
  assert(strstr(obtained, expected) == NULL);
  environment_destroy(environment, 1);
}

#endif
