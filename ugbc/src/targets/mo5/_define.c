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
 * @brief Check if audio is supported [`mo5`]
 *
 * This function belongs to the target-specific validation layer
 * of the ugBASIC compiler. It verifies that the numeric identifier
 * `_value`—obtained by transcoding a keyword that specifies audio
 * hardware-is compatible with the current compilation platform/target,
 * that is Thomson MO5. No audio is supported.
 *
 * @param _environment Pointer to the current compilation context. It
 *      contains information regarding the active hardware target (e.g.,
 *      the computer or console family/model), the state of the
 *      parser/semantic analyzer, and any relevant compilation options.
 * @param _value Integer code corresponding to the requested audio chip
 *      or subsystem (e.g., a constant or enum derived from the name of
 *      the audio hardware as specified in the source code).
 * @return int It returns `1` if it is supported by the current target,
 *      `0` otherwise.
 */
int target_define_audio_check(Environment *_environment, int _value) {
  return 0;
}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_target_define_audio_check() {
  Environment *environment = test_initialize_environment();
  assert(target_define_audio_check(environment, ADN_AY8910) == 0);
  assert(target_define_audio_check(environment, ADN_DAC1) == 0);
  assert(target_define_audio_check(environment, ADN_SN76489) == 0);
  assert(target_define_audio_check(environment, ADN_SID) == 0);
  assert(target_define_audio_check(environment, ADN_POKEY) == 0);
  environment_destroy(environment, 1);
}

#endif
