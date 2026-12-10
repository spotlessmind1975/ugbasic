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

#include "../../../ugbc.h"

#if defined(__pc1403__)

extern char DATATYPE_AS_STRING[][32];

/**
 * @brief Configure the embedded modules for targets with CPU SC61860
 *
 * The function configures the fields related to embedded resources/routines
 * within the ugBASIC compilation context (`_environment`). This enables the
 * loading and invocation of external or built-in assembly (ASM) modules, as an
 * alternative to generating an inline version of the same functionality.
 * Coosing between inline expansion and calling an embedded ASM routine allows
 * for balancing execution speed against memory footprint (ROM/RAM) across
 * various target CPUs, in particular for Motorola 6309.
 *
 * @param _environment A pointer to the current compilation environment
 * structure, which contains the state, options, and code-generation flags.
 */
void environment_setup_embedded(Environment *_environment) {

  _environment->embedded.cpu_fill_blocks = 1;
  _environment->embedded.cpu_fill = 1;
  _environment->embedded.cpu_math_div2_const_8bit = 1;
  _environment->embedded.cpu_math_mul_8bit_to_16bit = 1;
  _environment->embedded.cpu_math_div_8bit_to_8bit = 1;
  _environment->embedded.cpu_math_div2_const_8bit = 1;
  _environment->embedded.cpu_math_div2_const_16bit = 1;
  _environment->embedded.cpu_math_mul2_const_8bit = 1;
  _environment->embedded.cpu_math_mul2_const_16bit = 1;
  _environment->embedded.cpu_math_mul_16bit_to_32bit = 1;
  _environment->embedded.cpu_math_div_16bit_to_16bit = 1;
  _environment->embedded.cpu_math_div_32bit_to_16bit = 1;
  _environment->embedded.cpu_random = 1;
  _environment->embedded.cpu_mem_move = 1;
  _environment->embedded.cpu_uppercase = 1;
  _environment->embedded.cpu_lowercase = 1;
  _environment->embedded.cpu_hex_to_string = 1;
  _environment->embedded.cpu_string_sub = 1;
  _environment->embedded.cpu_less_than_8bit = 1;
  _environment->embedded.cpu_less_than_16bit = 1;
  _environment->embedded.cpu_less_than_32bit = 1;
  _environment->embedded.cpu_math_div2_const_16bit = 1;
  _environment->embedded.cpu_msc1_uncompress = 1;
  _environment->embedded.cpu_compare_16bit = 1;
  _environment->embedded.cpu_compare_32bit = 1;
  _environment->embedded.cpu_bit_inplace = 1;
  _environment->embedded.cpu_bit_check_extended = 1;
  _environment->embedded.cpu_flip = 1;
  _environment->embedded.cpu_combine_nibbles = 1;
  _environment->embedded.cpu_swap_8bit =
      1; // useless, cpu_swap_8bit shares code
  _environment->embedded.cpu_swap_16bit =
      1; // useless, cpu_swap_8bit shares code
  _environment->embedded.cpu_swap_32bit =
      1; // useless, cpu_swap_8bit shares code
}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_environment_setup_embedded() {

  Environment *environment = environment_create();
  environment_setup_embedded(environment);

  assert(environment->embedded.cpu_fill_blocks == 1);
  assert(environment->embedded.cpu_fill == 1);
  assert(environment->embedded.cpu_math_div2_const_8bit == 1);
  assert(environment->embedded.cpu_math_mul_8bit_to_16bit == 1);
  assert(environment->embedded.cpu_math_div_8bit_to_8bit == 1);
  assert(environment->embedded.cpu_math_div2_const_8bit == 1);
  assert(environment->embedded.cpu_math_div2_const_16bit == 1);
  assert(environment->embedded.cpu_math_mul2_const_8bit == 1);
  assert(environment->embedded.cpu_math_mul2_const_16bit == 1);
  assert(environment->embedded.cpu_math_mul_16bit_to_32bit == 1);
  assert(environment->embedded.cpu_math_div_16bit_to_16bit == 1);
  assert(environment->embedded.cpu_math_div_32bit_to_16bit == 1);
  assert(environment->embedded.cpu_random == 1);
  assert(environment->embedded.cpu_mem_move == 1);
  assert(environment->embedded.cpu_uppercase == 1);
  assert(environment->embedded.cpu_lowercase == 1);
  assert(environment->embedded.cpu_hex_to_string == 1);
  assert(environment->embedded.cpu_string_sub == 1);
  assert(environment->embedded.cpu_less_than_8bit == 1);
  assert(environment->embedded.cpu_less_than_16bit == 1);
  assert(environment->embedded.cpu_less_than_32bit == 1);
  assert(environment->embedded.cpu_math_div2_const_16bit == 1);
  assert(environment->embedded.cpu_msc1_uncompress == 1);
  assert(environment->embedded.cpu_compare_16bit == 1);
  assert(environment->embedded.cpu_compare_32bit == 1);
  assert(environment->embedded.cpu_bit_inplace == 1);
  assert(environment->embedded.cpu_bit_check_extended == 1);
  assert(environment->embedded.cpu_flip == 1);
  assert(environment->embedded.cpu_combine_nibbles == 1);
  assert(environment->embedded.cpu_swap_8bit ==
         1); // useless, cpu_swap_8bit shares code
  assert(environment->embedded.cpu_swap_16bit ==
         1); // useless, cpu_swap_8bit shares code
  assert(environment->embedded.cpu_swap_32bit ==
         1); // useless, cpu_swap_8bit shares code
  environment_destroy(environment, 1);
}

#endif

#endif