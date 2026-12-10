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

void target_initialization(Environment *_environment) {

  _environment->program.startingAddress = 0x2000;

  cpu_init(_environment);

#if defined(__atarixl__)
  MEMORY_AREA_DEFINE(MAT_RAM, 0xd800, 0xfff0);
#endif

  banks_init(_environment);

  _environment->audioConfig.async = 1;
  _environment->audioConfig.target = ADN_POKEY;

  // MEMORY_AREA_DEFINE( MAT_RAM, 0xb000, 0xbfff );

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

  // outhead0(".segment \"CODE\"");
  // outhead0(".proc MAINENTRY");

  // outhead0("CODESTART:");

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

  Environment *environment = environment_create();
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

  environment = environment_create();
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

  Environment *environment = environment_create();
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

  environment = environment_create();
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
