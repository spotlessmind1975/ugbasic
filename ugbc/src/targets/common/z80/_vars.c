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

#if defined(__c128z__) || defined(__msx1__) || defined(__coleco__) ||          \
    defined(__cpc__) || defined(__sc3000__) || defined(__sg1000__) ||          \
    defined(__vg5000__) || defined(__zx__) || defined(__vz200__)

/****************************************************************************
 * CODE SECTION
 ****************************************************************************/

extern char DATATYPE_AS_STRING[][32];

/**
 * @brief Emit assembly code for a 16 bit constant [z80]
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

/**
 * @brief Emit assembly code for a 16 bit constant with offset [z80]
 *
 * This is a code generation function that emits assembly directives or
 * instructions—specific to the current target/assembler—to define a symbolic
 * constant (`_name`) expressed as the sum of a previously defined constant
 * (`_relative`) and a 16-bit constant offset (`_value`). No value returned; the
 * side effect is the writing of the symbolic definition to the output buffer or
 * stream associated with `_environment`.  It allows for the definition of
 * fields or entries relative to a base address. If the value of `_relative`
 * changes (or if the segment is moved during linking/assembling), all derived
 * constants are updated automatically, eliminating the need for recalculation.
 * Moreover, it avoids the duplication of "hard-coded" numeric constants when
 * the assembler supports constant expressions involving offsets.
 *
 * @param _environment Pointer to the compilation/target context (containing
 *      assembler syntax, symbol naming rules, and the emission buffer);
 * @param _name The name of the new constant to be defined in the generated
 *      assembly code.
 * @param _relative The name of a previously defined constant or symbolic label,
 *      relative to which the value is calculated.
 * @param _value A constant offset intended to be treated as—or constrained to—a
 *      16-bit value.
 */
void target_vars_emit_constant_integer_relative(Environment *_environment,
                                                char *_name, char *_relative,
                                                int _value) {

  outhead3("%s = %s+$%4.4x", _name, _relative, _value);
}

void vars_emit_byte(Environment *_environment, char *_name, int _value) {
  if (_name) {
    outline2("%s: defb $%2.2x", _name, (unsigned char)(_value & 0xff));
  } else {
    outline1(" defb $%2.2x", (unsigned char)(_value & 0xff));
  }
}

void vars_emit_word(Environment *_environment, char *_name, int _value) {
  if (_name) {
    outline2("%s:  defw $%4.4x", _name, (unsigned int)(_value & 0xffff));
  } else {
    outline1(" defw $%4.4x", (unsigned int)(_value & 0xffff));
  }
}

void vars_emit_dword(Environment *_environment, char *_name, int _value) {
  if (_name) {
    outline3("%s:  defw $%4.4x,$%4.4x", _name, (unsigned int)(_value & 0xffff),
             (unsigned int)((_value >> 16) & 0xffff));
  } else {
    outline2(" defw $%4.4x,$%4.4x", (unsigned int)(_value & 0xffff),
             (unsigned int)((_value >> 16) & 0xffff));
  }
}

void vars_emit_number(Environment *_environment, char *_name, int _value) {
  if (_name) {
    outline3("%s:  defw $%4.4x,$%4.4x", _name, (unsigned int)(_value & 0xffff),
             (unsigned int)((_value >> 16) & 0xffff));
    if (_environment->numberConfig.maxBytes > 4) {
      out0(" db ");
      for (int i = 0; i < (_environment->numberConfig.maxBytes - 4); ++i) {
        out0("0x0");
        if (i == (_environment->numberConfig.maxBytes - 5)) {
          outline0(" ");
        } else {
          out0(", ");
        }
      }
    }
  } else {
    outline2(" defw $%4.4x,$%4.4x", (unsigned int)(_value & 0xffff),
             (unsigned int)((_value >> 16) & 0xffff));
    if (_environment->numberConfig.maxBytes > 4) {
      out0(" db ");
      for (int i = 0; i < (_environment->numberConfig.maxBytes - 4); ++i) {
        out0("0x0");
        if (i == (_environment->numberConfig.maxBytes - 5)) {
          outline0(" ");
        } else {
          out0(", ");
        }
      }
    }
  }
}

/**
 * @brief Generate offsets for virtual sequences (strips) [z80]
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
                             Strip *_strips) {

  int maxId = 0;
  Strip *actual = _strips;
  while (actual) {
    if (maxId <= actual->id) {
      maxId = actual->id + 1;
    }
    actual = actual->next;
  }
  int i = 0;
  for (i = 0; i < maxId; ++i) {
    Strip *actual = _strips;
    while (actual) {
      if (actual->id == i) {
        outhead2("%sstrip%d:", _name, i);
        for (int j = 0; j < actual->count; ++j) {
          outline1("db $%2.2x", actual->frames[j]);
        }
        break;
      }
      actual = actual->next;
    }
  }

  actual = _strips;
  i = 0;
  outhead1("%sstrip:", _name);

  for (i = 0; i < maxId; ++i) {
    Strip *actual = _strips;
    while (actual) {
      if (actual->id == i) {
        outline2("defw %sstrip%d", _name, i);
        break;
      }
      actual = actual->next;
    }
    if (!actual) {
      outline0("defw $0000");
    }
  }
}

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

int test_target_vars_emit_constant_integer_relative() {

  {
    Environment *environment = test_initialize_environment();
    target_vars_emit_constant_integer_relative(environment, "prova", "provetta",
                                               42);
    char *expected = "prova = provetta+$002a";
    char *obtained = test_get_output_buffer(environment);
    assert(strstr(obtained, expected) != NULL);
    environment_destroy(environment, 1);
  }
}

int test_target_vars_emit_strips() {

  {
    Environment *environment = test_initialize_environment();
    Strip *strip = calloc(sizeof(Strip), 1);
    strip->id = 3;
    strip->frames[0] = 84;
    strip->frames[1] = 184;
    strip->count = 2;
    target_vars_emit_strips(environment, "test", strip);
    char *expected = "teststrip3:\n"
                     "\tdb $54\n"
                     "\tdb $b8\n"
                     "teststrip:\n"
                     "\tdefw $0000\n"
                     "\tdefw $0000\n"
                     "\tdefw $0000\n"
                     "\tdefw teststrip3\n";
    char *obtained = test_get_output_buffer(environment);
    assert(strstr(obtained, expected) != NULL);
    environment_destroy(environment, 1);
  }
}

#endif

#endif