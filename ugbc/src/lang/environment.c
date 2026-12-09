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
 * distributed under the License is distribut ed on an "AS IS" BASIS,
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

#include "../ugbc.h"

/**
 @brief Create a new environment

 Allocate space and reset (put to zero) the content of the
 Environment structure.

 @return Environment just created
*/
Environment *environment_create() {
  Environment *environment = malloc(sizeof(Environment));
  memset(environment, 0, sizeof(Environment));
  return environment;
}

/**
 @brief Setup default environment values

 @param _environment Environment to change
*/
void environment_setup_default(Environment *_environment) {

  _environment->optionClip = 1;
  _environment->optionReadSafe = 1;
  _environment->warningsEnabled = 0;
  _environment->defaultVariableType = VT_SWORD;
  _environment->peepholeOptimizationLimit = 16;
  _environment->floatType.precision = FT_FAST;
  _environment->numberConfig.maxBytes = 4;
  _environment->numberConfig.maxDigits = 10;
  _environment->temporaryPath = get_default_temporary_path();
  _environment->protothreadConfig.count = PROTOTHREAD_DEFAULT_COUNT;
  _environment->joystickConfig.sync = JOYSTICK_CONFIG_DEFAULT_SYNC;
  _environment->keyboardConfig.sync = KEYBOARD_CONFIG_DEFAULT_SYNC;
  _environment->printSafe = 1;
  _environment->putImageSafe = 1;
  _environment->getImageSafe = 1;
  _environment->keyboardConfig.latency =
      700 / MS_PER_TICK_FOR_VOS(_environment->videoOutputStandard);
  _environment->keyboardConfig.delay =
      150 / MS_PER_TICK_FOR_VOS(_environment->videoOutputStandard);
  _environment->keyboardConfig.release =
      150 / MS_PER_TICK_FOR_VOS(_environment->videoOutputStandard);
  _environment->defaultPenColor = DEFAULT_PEN_COLOR;
  _environment->defaultPaperColor = DEFAULT_PAPER_COLOR;
  _environment->defaultArraySize = 10;
  _environment->vestigialConfig.screenModeUnique = 1;
  _environment->horizontalScrollOff = 1;
  _environment->msc1DictionarySize = 32;
  _environment->optionExecAsGosub = 1;

#if defined(__pc128op__) || defined(__to8__)
  _environment->bankedLoadDefault = 1;
#endif

#if defined(__atari__) || defined(__atarixl__)
  _environment->outputFileType = OUTPUT_FILE_TYPE_XEX;
#elif defined(__c64__) || defined(__plus4__) || defined(__c16__) ||            \
    defined(__vic20__) || defined(__c128__) || defined(__c128z__)
  _environment->outputFileType = OUTPUT_FILE_TYPE_PRG;
#elif defined(__zx__)
  _environment->outputFileType = OUTPUT_FILE_TYPE_TAP;
#elif defined(__coco__) || defined(__cocob__) || defined(__coco3__) ||         \
    defined(__coco3b__)
  _environment->outputFileType = OUTPUT_FILE_TYPE_DSK;
#elif defined(__d32__) || defined(__d32b__) || defined(__d64__) ||             \
    defined(__d64b__)
  _environment->outputFileType = OUTPUT_FILE_TYPE_BIN;
#elif defined(__pc128op__) || defined(__to8__) || defined(__mo5__)
  _environment->outputFileType = OUTPUT_FILE_TYPE_K7_NEW;
#elif defined(__msx1__) || defined(__coleco__) || defined(__sc3000__) ||       \
    defined(__sg1000__)
  _environment->outputFileType = OUTPUT_FILE_TYPE_ROM;
#elif defined(__gb__)
  _environment->outputFileType = OUTPUT_FILE_TYPE_GB;
#elif defined(__pccga__)
  _environment->outputFileType = OUTPUT_FILE_TYPE_COM;
#elif defined(__cpc__)
  _environment->outputFileType = OUTPUT_FILE_TYPE_DSK;
#elif defined(__vg5000__)
  _environment->outputFileType = OUTPUT_FILE_TYPE_K7_NEW;
#elif defined(__c64reu__)
  _environment->outputFileType = OUTPUT_FILE_TYPE_D64;
#elif defined(__pc1403__)
  _environment->outputFileType = OUTPUT_FILE_TYPE_RAM;
#elif defined(__vz__)
  _environment->outputFileType = OUTPUT_FILE_TYPE_VZ;
#endif
}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_environment_create() {

  char *expected = calloc(1, sizeof(Environment));

  assert(environment_create() != NULL);
  assert(memcmp(environment_create(), expected, sizeof(Environment)) == 0);
}

int test_environment_setup_default() {

  Environment *environment = environment_create();
  environment_setup_default(environment);

  assert(environment->optionClip == 1);
  assert(environment->optionReadSafe == 1);
  assert(environment->warningsEnabled == 0);
  assert(environment->defaultVariableType == VT_SWORD);
  assert(environment->peepholeOptimizationLimit == 16);
  assert(environment->floatType.precision == FT_FAST);
  assert(environment->numberConfig.maxBytes == 4);
  assert(environment->numberConfig.maxDigits == 10);
  assert(strcmp(environment->temporaryPath, get_default_temporary_path()) == 0);
  assert(environment->protothreadConfig.count == PROTOTHREAD_DEFAULT_COUNT);
  assert(environment->joystickConfig.sync == JOYSTICK_CONFIG_DEFAULT_SYNC);
  assert(environment->keyboardConfig.sync == KEYBOARD_CONFIG_DEFAULT_SYNC);
  assert(environment->printSafe == 1);
  assert(environment->putImageSafe == 1);
  assert(environment->getImageSafe == 1);
  assert(environment->keyboardConfig.latency ==
         700 / MS_PER_TICK_FOR_VOS(environment->videoOutputStandard));
  assert(environment->keyboardConfig.delay ==
         150 / MS_PER_TICK_FOR_VOS(environment->videoOutputStandard));
  assert(environment->keyboardConfig.release ==
         150 / MS_PER_TICK_FOR_VOS(environment->videoOutputStandard));
  assert(environment->defaultPenColor == DEFAULT_PEN_COLOR);
  assert(environment->defaultPaperColor == DEFAULT_PAPER_COLOR);
  assert(environment->defaultArraySize == 10);
  assert(environment->vestigialConfig.screenModeUnique == 1);
  assert(environment->horizontalScrollOff == 1);
  assert(environment->msc1DictionarySize == 32);
  assert(environment->optionExecAsGosub == 1);

#if defined(__pc128op__) || defined(__to8__)
  assert(environment->bankedLoadDefault == 1);
#endif

#if defined(__atari__) || defined(__atarixl__)
  assert(environment->outputFileType == OUTPUT_FILE_TYPE_XEX);
#elif defined(__c64__) || defined(__plus4__) || defined(__c16__) ||            \
    defined(__vic20__) || defined(__c128__) || defined(__c128z__)
  assert(environment->outputFileType == OUTPUT_FILE_TYPE_PRG);
#elif defined(__zx__)
  assert(environment->outputFileType == OUTPUT_FILE_TYPE_TAP);
#elif defined(__coco__) || defined(__cocob__) || defined(__coco3__) ||         \
    defined(__coco3b__)
  assert(environment->outputFileType == OUTPUT_FILE_TYPE_DSK);
#elif defined(__d32__) || defined(__d32b__) || defined(__d64__) ||             \
    defined(__d64b__)
  assert(environment->outputFileType == OUTPUT_FILE_TYPE_BIN);
#elif defined(__pc128op__) || defined(__to8__) || defined(__mo5__)
  assert(environment->outputFileType == OUTPUT_FILE_TYPE_K7_NEW);
#elif defined(__msx1__) || defined(__coleco__) || defined(__sc3000__) ||       \
    defined(__sg1000__)
  assert(environment->outputFileType == OUTPUT_FILE_TYPE_ROM);
#elif defined(__gb__)
  assert(environment->outputFileType == OUTPUT_FILE_TYPE_GB);
#elif defined(__pccga__)
  assert(environment->outputFileType == OUTPUT_FILE_TYPE_COM);
#elif defined(__cpc__)
  assert(environment->outputFileType == OUTPUT_FILE_TYPE_DSK);
#elif defined(__vg5000__)
  assert(environment->outputFileType == OUTPUT_FILE_TYPE_K7_NEW);
#elif defined(__c64reu__)
  assert(environment->outputFileType == OUTPUT_FILE_TYPE_D64);
#elif defined(__pc1403__)
  assert(environment->outputFileType == OUTPUT_FILE_TYPE_RAM);
#elif defined(__vz__)
  assert(environment->outputFileType == OUTPUT_FILE_TYPE_VZ);
#endif
}

int test_environment_setup_embedded();

int suite_environment() {

  // environment_create
  test_environment_create();

  // environment_setup_embedded
  test_environment_setup_embedded();

  // environment_setup_default
  test_environment_setup_default();
}

#endif