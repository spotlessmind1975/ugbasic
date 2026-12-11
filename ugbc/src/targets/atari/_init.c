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
 * @brief Target initialization (`atari`/`atarixl`)
 *
 * This function for the `atari`/`atarixl` target (Atari 400/800/XEGS/XL)
 * configures the compilation environment and the target hardware to generate
 * executable code for the Atari 8-bit home computer family, preparing the CPU,
 * custom audio/video chips, symbols/addresses, linker, and runtime. It enables
 * and configures support for code generation and conventions specific to the
 * MOS 6502 microprocessor. Initializes the asynchronous audio generator,
 * leveraging the POKEY chipset. Imports the variables/addresses
 * `COLORMAPADDRESS`, `TEXTADDRESS`, and `DATAPTR` within the environment.
 * Prepares the linker configuration file with the appropriate memory
 * sections/segments for the Atari 400/800/XESG/XL. Sets up the assembly
 * modules—related to variables and the startup routine—for deployment.
 * Initializes the three dedicated chips of the Atari architecture: ANTIC
 * (display lists and graphical DMA), GTIA (graphics, colors, priorities, and
 * player-missile graphics), and POKEY (audio, keyboard/controller I/O, and
 * timers/interrupts). When support for generating 10-liner games is enabled,
 * the corresponding runtime is generated, including—where applicable—palette
 * preservation and variable initialization.
 *
 * @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 *
 */
void target_initialization(Environment *_environment) {

  _environment->program.startingAddress = 0x2000;

  cpu_init(_environment);

#if defined(__atarixl__)
  MEMORY_AREA_DEFINE(MAT_RAM, 0xd800, 0xfff0);
#endif

  banks_init(_environment);

  _environment->audioConfig.async = 1;
  _environment->audioConfig.target = ADN_POKEY;

  variable_import(_environment, "COLORMAPADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COLORMAPADDRESS");
  variable_import(_environment, "TEXTADDRESS", VT_ADDRESS, 0xa000);
  variable_global(_environment, "TEXTADDRESS");
  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0x0000);
  variable_global(_environment, "DATAPTR");

  if (!_environment->configurationFileName) {
    char configurationFileName[MAX_TEMPORARY_STORAGE];
    sprintf(configurationFileName, "%s.cfg",
            get_temporary_filename(_environment));
    _environment->configurationFileName = strdup(configurationFileName);
  }

  _environment->configurationFile =
      fopen(_environment->configurationFileName, "wt");

  if (!_environment->configurationFile) {
    fprintf(stderr, "Unable to open configuration file: %s\n",
            _environment->configurationFileName
                ? _environment->configurationFileName
                : "(temporary)");
    exit(EXIT_FAILURE);
  }

  deploy_preferred(vars, src_hw_atari_vars_asm);

  variable_define(_environment, "COLORMAPADDRESS", VT_ADDRESS, 0xD800);
  variable_global(_environment, "COLORMAPADDRESS");

  setup_text_variables(_environment);

  deploy_preferred(startup, src_hw_atari_startup_asm);
  cpu_call(_environment, "ATARISTARTUP");

  antic_initialization(_environment);
  gtia_initialization(_environment);
  pokey_initialization(_environment);

  if (_environment->tenLinerRulesEnforced) {
    shell_injection(_environment);
    if (_environment->vestigialConfig.palettePreserve) {
      outline0("LDA #$0");
      outline0("STA PALETTEPRESERVEUSED");
    }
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

#if defined(__atari__)

int test_target_initialization() {

  Environment *environment = test_initialize_environment();
  onment();
  target_initialization(environment);

  assert(environment->program.startingAddress == 0x2000);
  assert(environment->memoryAreas == NULL);

  assert(environment->audioConfig.async == 1);
  assert(environment->audioConfig.target == ADN_POKEY);
  assert(environment->variables != NULL);

  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS")->value ==
         0x0000);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(environment->configurationFileName != NULL);
  assert(environment->configurationFile != NULL);

  FILE *output = tmpfile();
  buffered_output(environment, output);
  int expectedSize = ftell(output);
  char *expected = malloc(expectedSize);
  rewind(output);
  (void)!fread(expected, 1, expectedSize, output);
  fclose(output);

  assert(strstr(expected, "MATHPTR0 = $84") == NULL);
  assert(strstr(expected, "ATARISTARTUP:") == NULL);
  assert(strstr(expected, "JSR ATARISTARTUP") != NULL);
  environment_destroy(environment, 1);

  /////////////////////////////

  environment = test_initialize_environment();
  onment();
  environment->tenLinerRulesEnforced = 1;
  environment->vestigialConfig.palettePreserve = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);

  assert(environment->program.startingAddress == 0x2000);
  assert(environment->memoryAreas == NULL);

  assert(environment->audioConfig.async == 1);
  assert(environment->audioConfig.target == ADN_POKEY);
  assert(environment->variables != NULL);

  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS")->value ==
         0x0000);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(environment->configurationFileName != NULL);
  assert(environment->configurationFile != NULL);

  output = tmpfile();
  buffered_output(environment, output);
  expectedSize = ftell(output);
  expected = malloc(expectedSize);
  rewind(output);
  (void)!fread(expected, 1, expectedSize, output);
  fclose(output);

  assert(strstr(expected, "MATHPTR0 = $84") == NULL);
  assert(strstr(expected, "ATARISTARTUP:") == NULL);
  assert(strstr(expected, "JSR ATARISTARTUP") != NULL);
  environment_destroy(environment, 1);
}

#endif

#if defined(__atarixl__)

int test_target_initialization() {

  Environment *environment = test_initialize_environment();
  target_initialization(environment);
  environment_destroy(environment, 1);

  assert(environment->program.startingAddress == 0x2000);
  assert(environment->memoryAreas != NULL);
  assert(environment->memoryAreas->type == MAT_RAM);
  assert(environment->memoryAreas->start == 0xd800);
  assert(environment->memoryAreas->end == 0xfff0);

  assert(environment->audioConfig.async == 1);
  assert(environment->audioConfig.target == ADN_POKEY);
  assert(environment->variables != NULL);

  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS")->value ==
         0x0000);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(environment->configurationFileName != NULL);
  assert(environment->configurationFile != NULL);

  FILE *output = tmpfile();
  buffered_output(environment, output);
  int expectedSize = ftell(output);
  char *expected = malloc(expectedSize);
  rewind(output);
  (void)!fread(expected, 1, expectedSize, output);
  fclose(output);

  assert(strstr(expected, "MATHPTR0 = $84") == NULL);
  assert(strstr(expected, "ATARISTARTUP:") == NULL);
  assert(strstr(expected, "JSR ATARISTARTUP") != NULL);

  /////////////////////////////

  environment = test_initialize_environment();
  onment();
  environment->tenLinerRulesEnforced = 1;
  environment->vestigialConfig.palettePreserve = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);

  assert(environment->program.startingAddress == 0x2000);
  assert(environment->memoryAreas != NULL);
  assert(environment->memoryAreas->type == MAT_RAM);
  assert(environment->memoryAreas->start == 0xd800);
  assert(environment->memoryAreas->end == 0xfff0);

  assert(environment->audioConfig.async == 1);
  assert(environment->audioConfig.target == ADN_POKEY);
  assert(environment->variables != NULL);

  assert(variable_find(environment->variables, "COLORMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COLORMAPADDRESS")->value ==
         0x0000);
  assert(variable_find(environment->variables, "TEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(environment->configurationFileName != NULL);
  assert(environment->configurationFile != NULL);

  output = tmpfile();
  buffered_output(environment, output);
  expectedSize = ftell(output);
  expected = malloc(expectedSize);
  rewind(output);
  (void)!fread(expected, 1, expectedSize, output);
  fclose(output);

  assert(strstr(expected, "MATHPTR0 = $84") == NULL);
  assert(strstr(expected, "ATARISTARTUP:") == NULL);
  assert(strstr(expected, "JSR ATARISTARTUP") != NULL);
  environment_destroy(environment, 1);
}

#endif

#endif
