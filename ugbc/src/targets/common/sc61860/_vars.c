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

#include "../../../ugbc.h"

#if defined(__pc1403__)

/****************************************************************************
 * CODE SECTION
 ****************************************************************************/

extern char DATATYPE_AS_STRING[][32];

/**
 * @brief Emit assembly code for a 16 bit constant [sc61860]
 *
 * This function is a code generation function that emits assembly
 * directives or instructions specific to the current architecture/target,
 * in order to define a 16-bit integer constant associated with the symbol
 * `_name`, having the value `_value`. It may apply prefixes, suffixes, or
 * name mangling rules required by the target assembler (for instance,
 * to avoid collisions with reserved keywords or register names).
 * It processes the `_value` according to the target's conventions (e.g.,
 * 16-bit truncation, handling of signs/two's complement, or overflow
 * checks, depending on the specific implementation). Then, it writes
 * the symbolic definition using the syntax of the target assembler.
 * It generally does not allocate RAM that can be modified at runtime; it
 * associates a name with a value known at assembly time—useful for fixed
 * addresses, masks, sizes, or immediate values.
 *
 * @param _environment Pointer to the compilation/target context.
 * @param _name The symbolic name (label/identifier) ​​for the constant
 *    within the generated assembly code.
 * @param _value The numeric value of the constant, intended to be
 *      represented or constrained as a 16-bit integer.
 */
void target_vars_emit_constant_integer(Environment *_environment, char *_name,
                                       int _value) {

  outhead2("%s = $%4.4x", _name, _value);
}

void vars_emit_byte(Environment *_environment, char *_name, int _value) {
  if (_name) {
    outline2("%s: .db 0x%2.2x", _name, (unsigned char)(_value & 0xff));
  } else {
    outline1(" .db 0x%2.2x", (unsigned char)(_value & 0xff));
  }
}

void vars_emit_word(Environment *_environment, char *_name, int _value) {
  if (_name) {
    outline3("%s:  .db 0x%2.2x, 0x%2.2x", _name, (unsigned char)(_value & 0xff),
             (unsigned char)((_value >> 8) & 0xff));
  } else {
    outline2(" .db 0x%2.2x, 0x%2.2x", (unsigned char)(_value & 0xff),
             (unsigned char)((_value >> 8) & 0xff));
  }
}

void vars_emit_dword(Environment *_environment, char *_name, int _value) {
  if (_name) {
    outline5("%s: .db 0x%2.2x, 0x%2.2x, 0x%2.2x, 0x%2.2x", _name,
             (unsigned char)(_value & 0xff),
             (unsigned char)((_value >> 8) & 0xff),
             (unsigned char)((_value >> 16) & 0xff),
             (unsigned char)((_value >> 24) & 0xff));
  } else {
    outline4(" .db 0x%2.2x, 0x%2.2x, 0x%2.2x, 0x%2.2x",
             (unsigned char)(_value & 0xff),
             (unsigned char)((_value >> 8) & 0xff),
             (unsigned char)((_value >> 16) & 0xff),
             (unsigned char)((_value >> 24) & 0xff));
  }
}

void vars_emit_number(Environment *_environment, char *_name, int _value) {
  if (_name) {
    outline5("%s: .db 0x%2.2x, 0x%2.2x, 0x%2.2x, 0x%2.2x", _name,
             (unsigned char)(_value & 0xff),
             (unsigned char)((_value >> 8) & 0xff),
             (unsigned char)((_value >> 16) & 0xff),
             (unsigned char)((_value >> 24) & 0xff));
    out(" .db");
    for (int i = 0; i < (_environment->numberConfig.maxBytes - 4); ++i) {
      out("0x0");
      if (i == (_environment->numberConfig.maxBytes - 5)) {
        outline0(" ");
      } else {
        out(", ");
      }
    }
  } else {
    outline4(" .db 0x%2.2x, 0x%2.2x, 0x%2.2x, 0x%2.2x",
             (unsigned char)(_value & 0xff),
             (unsigned char)((_value >> 8) & 0xff),
             (unsigned char)((_value >> 16) & 0xff),
             (unsigned char)((_value >> 24) & 0xff));
    out(" .db");
    for (int i = 0; i < (_environment->numberConfig.maxBytes - 4); ++i) {
      out("0x0");
      if (i == (_environment->numberConfig.maxBytes - 5)) {
        outline0(" ");
      } else {
        out(", ");
      }
    }
  }
}

/**
 * @brief Generate offsets for virtual sequences (strips) [sc61860] [incomplete]
 *
 * This function is a code generation routine that emits target-specific
 * assembly constructs to calculate offsets within a memory space organized
 * as an atlas (for example, a sprite sheet or tileset). These offsets define
 * virtual sequences of frames (strips): the frames do not need to be
 * contiguous in memory and may include repetitions. Instead of duplicating
 * graphical data for every animation, the atlas remains a single entity, and
 * the sequences act as layers of indirection. An animation can jump from one
 * frame to another at arbitrary positions within the atlas. The same frame
 * can appear multiple times within a single sequence without requiring
 * additional bitmap bytes. The function translates the description found in
 * `_strips` into assembly constructs (offset tables, constants, or symbols
 * indexed by `_name`), allowing the runtime to retrieve the next frame via
 * an index or pointer.
 *
 * @param _environment Pointer to the compilation/target context.
 * @param _name Name associated with the set of emitted strips.
 * @param _strips Pointer to the structure that describes the virtual sequences,
 *      their references to frames within the atlas, and any potential
 *      chaining.
 */
void target_vars_emit_strips(Environment *_environment, char *_name,
                             Strip *_strips) {}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_target_vars_emit_constant_integer() {

  {
    Environment *environment = test_initialize_environment();
    target_vars_emit_constant_integer(environment, "prova", 42);
    char *expected = "prova = $002a";
    char *obtained = test_get_output_buffer(environment);
    assert(strstr(obtained, expected) != NULL);
    environment_destroy(environment, 1);
  }
}

int test_target_vars_emit_strips() {}

#endif

#endif