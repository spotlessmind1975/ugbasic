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

void target_prepare_finalization(Environment *_environment) {}

/**
 * @brief Target finalization (`mo5`)
 *
 * This function concludes the assembly code generation phase for the
 * Thomson MO5 target. It receives a pointer to the compilation
 * context, and finalizes the assembly file in preparation for
 * the assembly, linking, and binary/executable generation stages
 * for the Thomson MO5. It Completes or emits the routines, tables,
 * and hooks associated with the EF936x video controller that remained
 * open or conditional during the program's compilation. It incorporates
 * an assembly block containing symbols, constants, and definitions that
 * are conditional upon the presence of specific features or options
 * enabled (such as graphics, audio/buzzer support, input handling,
 * or runtime structures). In this way, the assembler includes or
 * excludes variables and their associated references based on what the
 * program actually uses. If the program has used `DATA` statements,
 * the function emits a small epilogue designed to ensure that the
 * pointer/read stream correctly reaches the initial data (for example,
 * by aligning or positioning the label/structure at the start of the
 * `DATA` block immediately after the main code stream—preventing the
 * code from accidentally "falling into" the data, and ensuring that
 * `READ`/`RESTORE` routines locate the exact beginning of the table).
 *
 *  @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */
void target_finalization(Environment *_environment) {

  ef936x_finalization(_environment);

  deploy(vars2, src_hw_mo5_vars2_asm);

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
}

#endif
