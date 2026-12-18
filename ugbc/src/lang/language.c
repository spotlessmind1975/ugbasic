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

/*------------------------------------------------------------------------*/
/* SCREEN MODE MANAGEMENT
/*------------------------------------------------------------------------*/

/**
 * @brief Find out a screen mode by characteristics
 *
 * This function selects, from among the graphics modes supported
 * by the ugBASIC source's compilation target, the one that best
 * approximates the specified requirements. The algorithm evaluates
 * the candidates by calculating the sum of the distances for the
 * requested parameters (ignoring any set to `0`) and returns a
 * pointer to the `ScreenMode` structure corresponding to the chosen
 * mode. It considesr the graphics modes (`ScreenMode`) available within
 * the `_environment` context for the target in use. For each candidate
 * mode, calculate the sum of the distances (differences) relative to all
 * parameters that are not set to `0`. Choose the mode with the lowest
 * total distance (i.e., the one closest to the requested specifications).
 *
 * @param _environment The compilation context, relating to the current
 *      target and its available graphics modes.
 * @param _bitmap Indicates a preference for either a bitmap or
 *  text-based (tile) mode.
 * @param _width Desired screen width (in pixels or target-specific units).
 * @param _height Desired screen height (in pixels or target-specific units).
 * @param _colors Desired number of colors.
 * @param _tile_width Desired tile or character width.
 * @param _tile_height Desired tile or character height.
 * @return ScreenMode* Pointer to the `ScreenMode` that describes the selected
 *      mode (or `NULL` if no compatible/available modes exist, depending on
 *      the target implementation).
 */
ScreenMode *screen_mode_find_by_suggestion(Environment *_environment,
                                           int _bitmap, int _width, int _height,
                                           int _colors, int _tile_width,
                                           int _tile_height) {

  ScreenMode *screenMode = _environment->screenModes;
  ScreenMode *firstMode = NULL;

  while (screenMode) {
    if (screenMode->bitmap == _bitmap) {
      firstMode = screenMode;
      break;
    }
    screenMode = screenMode->next;
  }

  if (!_width && !_height && !_colors) {
    return firstMode;
  }

  screenMode = _environment->screenModes;
  ScreenMode *bestMode = NULL;

  while (screenMode) {
    if (screenMode->bitmap == _bitmap) {
      screenMode->score = 1000;
      if (_width < 0) {
        screenMode->score -= abs(screenMode->width + _width);
      } else if (_height < 0) {
        screenMode->score -= abs(screenMode->width + _height);
      } else {
        screenMode->score -= (_width) ? (abs(_width - screenMode->width)) : 0;
        screenMode->score -=
            (_height) ? (abs(_height - screenMode->height)) : 0;
        screenMode->score -=
            (_colors) ? (abs(_colors - screenMode->colors) * 100) : 0;
        screenMode->score -=
            (_tile_width) ? (abs(_tile_width - screenMode->tileWidth) * 10) : 0;
        screenMode->score -=
            (_tile_height) ? (abs(_tile_height - screenMode->tileHeight) * 10)
                           : 0;
      }
    } else {
      screenMode->score = -1000;
    }
    screenMode = screenMode->next;
  }

  screenMode = _environment->screenModes;
  bestMode = firstMode;

  if (firstMode) {
    while (screenMode) {
      if (screenMode->score > bestMode->score) {
        bestMode = screenMode;
      }
      screenMode = screenMode->next;
    }
  }

  return bestMode;
}

/**
 * @brief Find out a screen mode by id
 *
 * The function searches through all the graphics modes supported by
 * the target for which the ugBASIC source code is being compiled,
 * looking for the one associated with the specified `_id`. It returns
 * a pointer to the found `ScreenMode` structure, or `NULL` if no
 * matching identifier is found.
 *
 * @param _environment Pointer to the compilation context, which contains
 *      information about the current target and the list of available graphics
 *      modes.
 * @param _id The numeric identifier of the graphics mode to search for.
 * @return ScreenMode* Pointer to the `ScreenMode` structure that describes the
 *      graphics mode with the identifier `_id`, `NULL` if no graphics mode with
 *      the requested identifier exists for the current target.
 */
ScreenMode *screen_mode_find_by_id(Environment *_environment, int _id) {

  ScreenMode *screenMode = _environment->screenModes;
  ScreenMode *firstMode = NULL;

  while (screenMode) {
    if (screenMode->id == _id) {
      firstMode = screenMode;
      break;
    }
    screenMode = screenMode->next;
  }

  return firstMode;
}

/**
 * @brief Count selected screen modes up to now
 *
 * This function returns the number of graphics modes (`ScreenMode`)
 * selected up to a given point during the compilation of ugBASIC source
 * code for the current target.
 *
 * @param _environment Pointer to the compilation context for the current
 *      target, from which information regarding the graphics modes selected
 *      thus far is retrieved. |
 * @return int Returns the count (an integer greater than or equal to `0`) of
 *      graphics modes selected up to the moment the function is called.
 */
int screen_mode_selected_count(Environment *_environment) {

  int result = 0;
  ScreenMode *screenMode = _environment->screenModes;

  while (screenMode) {
    if (screenMode->selected) {
      ++result;
    }
    screenMode = screenMode->next;
  }

  return result;
}

/**
 * @brief Reset selected screen modes up to now
 *
 * This function resets the selection state of screen modes within
 * the ugBASIC compilation context, clearing any previous selections
 * so that no graphics mode remains selected.
 *
 * @param _environment Pointer to the compilation context for the current
 *          target, which maintains the state of selected screen modes.
 */
void screen_mode_selected_reset(Environment *_environment) {

  ScreenMode *screenMode = _environment->screenModes;

  while (screenMode) {
    screenMode->selected = 0;
    screenMode = screenMode->next;
  }
}

/**
 * @brief Find the user defined type by name
 *
 * This function allows the compiler to resolve a user-defined type (or any
 * type registered within the compilation environment's type table/list)
 * based on its textual name, `_name`. In practice, it is used during
 * syntactic/semantic analysis, variable declaration, compatibility
 * checks, and code generation to verify the existence of a type and
 * retrieve its associated metadata.
 *
 * @param _environment Pointer to the current compilation context. It contains
 *      the program state, symbol tables, any active scopes/environments,
 *    and the list/registry of already defined types (`Type`).
 * @param _name: String representing the name of the type to be searched
 *    for (e.g., the name of a `TYPE` or a user-defined type/alias within
 *    the ugBASIC source code).
 * @return Type* Pointer to the structure describing the found type (containing
 *    information such as size, fields, alignment, flags, etc.), which can
 *    be used by subsequent stages of the compilation process. The value `NULL`
 *    is returned if no type with that name exists.
 */
Type *type_find(Environment *_environment, char *_name) {

  Type *current = _environment->types;

  while (current) {
    if (strcmp(current->name, _name) == 0) {
      return current;
    }
    current = current->next;
  }

  return NULL;
}

/**
 * @brief Find the copper list by name
 *
 * This function allows the compiler to search for and retrieve a user-defined
 * copper list within the current compilation environment, based on its name
 * (`_name`). It is typically used during parsing, semantic analysis, and
 * code/instruction generation to verify that a list exists, prevent
 * duplicates, or link commands/updates to the correct list.
 *
 * @param _environment: Pointer to the current compilation context, which
 *      holds the program state, control structures, and the list/registry
 *      of previously declared `CopperList` objects.
 * @param _name: String representing the identifier of the copper list to
 *      be searched for.
 * @return CopperList* Pointer to the structure describing the copper list
 *      that was found (containing instructions, addresses, hardware targets,
 *      flags, etc.). NULL is returned if no copper list with that name
 *      exists.
 */
CopperList *copper_list_find(Environment *_environment, char *_name) {

  CopperList *actual = _environment->copperList;

  while (actual) {
    if (!_name) {
      if (!actual->name) {
        return actual;
      }
    } else {
      if (actual->name) {
        if (strcmp(actual->name, _name) == 0) {
          return actual;
        }
      }
    }
    actual = actual->next;
  }

  return NULL;
}

/**
 * @brief Look for a field of a user defined type
 *
 * This function is part of the user-defined type management system (e.g.,
 * `TYPE` structures) in the ugBASIC compiler. This function allows the compiler
 * to locate a specific field within a composite type (`Type`) based on its name
 * (`_name`). It is a fundamental component for resolving member access (e.g.,
 * `player.x`, `enemy.hp`), calculating offsets, and performing type checking
 * during semantic analysis and code generation.
 * @param _type Pointer to the user-defined type in which to search (typically
 *    containing metadata such as the type name, total size, alignment, and a
 *    list or array of `Field` structures).
 * @param _name String representing the name of the field to be resolved.
 * @return Field* Pointer to the structure describing the found field (typically
 *    containing information such as the field's type, relative offset, size,
 *    flags/qualifiers, and potentially a pointer to the next field. It returns
 *    `NULL` if the `_type` does not contain a field with the specified name, or
 *    if either `_type` or `_name` is invalid.
 */
Field *field_find(Type *_type, char *_name) {

  if (!_type)
    return NULL;

  Field *current = _type->first;

  while (current) {
    if (strcmp(current->name, _name) == 0) {
      return current;
    }
    current = current->next;
  }

  return NULL;
}

/**
 * @brief Check limits of (numeric) value against data type
 *
 * This function performs a static range/bounds check within the ugBASIC
 * compiler. It verifies whether the integer `_value` falls within the range
 * representable by the data type `_type`. This is useful during parsing,
 * semantic analysis, and constant folding (for instance, when handling constant
 * assignments, initializations, array bounds, or checks for `BYTE`, `WORD`,
 * `SIGNED` types, etc.) to prevent overflows or silent truncations.
 *
 * @param _type Identifier or enumeration representing the target primitive or
 *    scalar data type (e.g., 8-, 16-, or 32-bit signed/unsigned integers)
 * @param _value Integer value to be tested against the limits of `_type`
 * @return int 1 if `_value` is representable within `_type` (it falls within
 *    its minimum/maximum range, 0 if is not representable.
 */
int check_datatype_limits(VariableType _type, int _value) {

  if (VT_SIGNED(_type)) {
    switch (VT_BITWIDTH(_type)) {
    case 8:
      return abs(_value) <= 0x7f;
    case 16:
      return abs(_value) <= 0x7fff;
    case 32:
      return abs(_value) <= 0x7fffffff;
    default:
      return 0;
    }
  } else {
    switch (VT_BITWIDTH(_type)) {
    case 8:
      return (_value >= 0) && (_value <= 0xff);
    case 16:
      return (_value >= 0) && (_value <= 0xffff);
    case 32:
      return (_value >= 0) && (_value <= 0xffffffff);
    default:
      return 0;
    }
  }
}

/**
 * @brief Implicit definition of an array
 *
 * This handles the implicit declaration of BASIC-style arrays.
 * It ensures that an array named `_name` exists within the current
 * compilation environment before it is used or referenced. If it
 * has not already been explicitly declared (or registered in the
 * symbol/variable table), the function automatically creates it
 * as a one-dimensional array with a default size. The function does
 * not return a value; it operates via side effects by updating the
 * `_environment`.
 *
 * @param _environment Pointer to the current compilation context
 *      (including the symbol/variable table, language settings—such
 *      as `OPTION EXPLICIT` or default types—and scope state)
 * @param _name String representing the name of the array variable
 *      to be checked or created.
 *
 * @param _environment
 * @param _name
 */
void define_implicit_array_if_needed(Environment *_environment, char *_name) {
  if (!variable_exists(_environment, _name)) {
    if (_environment->optionExplicit) {
      CRITICAL_VARIABLE_UNDEFINED(_name);
    }
    memset(_environment->arrayDimensionsEach, 0,
           sizeof(int) * MAX_ARRAY_DIMENSIONS);
    _environment->arrayDimensions = 1;
    _environment->arrayDimensionsEach[0] = _environment->defaultArraySize;
    _environment->currentArray =
        variable_define(_environment, _name, VT_TARRAY, 0);
    variable_array_type(_environment, _name, _environment->defaultVariableType);
  }
}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_screen_mode_find_by_suggestion() {

  Environment *_environment = test_initialize_environment();
  assert(_environment->screenModes == NULL);
  assert(screen_mode_find_by_suggestion(_environment, 0, 40, 25, 16, 8, 8) ==
         NULL);
  assert(screen_mode_find_by_suggestion(_environment, 1, 160, 200, 16, 8, 8) ==
         NULL);
  environment_destroy(_environment, 1);

  _environment = test_initialize_environment();
  SCREEN_MODE_DEFINE(42, 0, 40, 25, 16, 8, 8, "first text");
  SCREEN_MODE_DEFINE(84, 0, 32, 20, 16, 8, 8, "second text");
  SCREEN_MODE_DEFINE(43, 1, 160, 200, 32, 8, 8, "first graphical");
  SCREEN_MODE_DEFINE(85, 1, 320, 400, 16, 8, 8, "second graphical");
  assert(_environment->screenModes != NULL);
  assert(screen_mode_find_by_suggestion(_environment, 0, 0, 0, 0, 0, 0)->id ==
         42);
  assert(screen_mode_find_by_suggestion(_environment, 1, 0, 0, 0, 0, 0)->id ==
         43);
  assert(screen_mode_find_by_suggestion(_environment, 0, 40, 25, 16, 8, 8) !=
         NULL);
  assert(
      screen_mode_find_by_suggestion(_environment, 0, 40, 25, 16, 8, 8)->id ==
      42);
  assert(screen_mode_find_by_suggestion(_environment, 0, 32, 20, 16, 8, 8) !=
         NULL);
  assert(
      screen_mode_find_by_suggestion(_environment, 0, 32, 20, 16, 8, 8)->id ==
      84);
  assert(screen_mode_find_by_suggestion(_environment, 1, 160, 200, 32, 8, 8) !=
         NULL);
  assert(
      screen_mode_find_by_suggestion(_environment, 1, 160, 200, 32, 8, 8)->id ==
      43);
  assert(screen_mode_find_by_suggestion(_environment, 1, 320, 400, 16, 8, 8) !=
         NULL);
  assert(
      screen_mode_find_by_suggestion(_environment, 1, 320, 400, 16, 8, 8)->id ==
      85);
  environment_destroy(_environment, 1);
}

int test_screen_mode_find_by_id() {

  Environment *_environment = test_initialize_environment();
  assert(_environment->screenModes == NULL);
  assert(screen_mode_find_by_id(_environment, 0) == NULL);
  assert(screen_mode_find_by_id(_environment, 1) == NULL);
  environment_destroy(_environment, 1);

  _environment = test_initialize_environment();
  SCREEN_MODE_DEFINE(42, 0, 40, 25, 16, 8, 8, "first text");
  SCREEN_MODE_DEFINE(84, 0, 32, 20, 16, 8, 8, "second text");
  SCREEN_MODE_DEFINE(43, 1, 160, 200, 32, 8, 8, "first graphical");
  SCREEN_MODE_DEFINE(85, 1, 320, 400, 16, 8, 8, "second graphical");
  assert(_environment->screenModes != NULL);
  assert(screen_mode_find_by_id(_environment, 42) != NULL);
  assert(screen_mode_find_by_id(_environment, 42)->id == 42);
  assert(screen_mode_find_by_id(_environment, 43) != NULL);
  assert(screen_mode_find_by_id(_environment, 43)->id == 43);
  assert(screen_mode_find_by_id(_environment, 84) != NULL);
  assert(screen_mode_find_by_id(_environment, 84)->id == 84);
  assert(screen_mode_find_by_id(_environment, 85) != NULL);
  assert(screen_mode_find_by_id(_environment, 85)->id == 85);
  environment_destroy(_environment, 1);
}

int test_screen_mode_selected_count() {

  Environment *_environment = test_initialize_environment();
  assert(_environment->screenModes == NULL);
  assert(screen_mode_selected_count(_environment) == 0);
  environment_destroy(_environment, 1);

  _environment = test_initialize_environment();
  SCREEN_MODE_DEFINE(42, 0, 40, 25, 16, 8, 8, "first text");
  SCREEN_MODE_DEFINE(84, 0, 32, 20, 16, 8, 8, "second text");
  SCREEN_MODE_DEFINE(43, 1, 160, 200, 32, 8, 8, "first graphical");
  SCREEN_MODE_DEFINE(85, 1, 320, 400, 16, 8, 8, "second graphical");
  assert(_environment->screenModes != NULL);
  assert(screen_mode_selected_count(_environment) == 0);
  assert(screen_mode_find_by_id(_environment, 42) != NULL);
  screen_mode_find_by_id(_environment, 42)->selected = 1;
  assert(screen_mode_selected_count(_environment) == 1);
  assert(screen_mode_find_by_id(_environment, 43) != NULL);
  screen_mode_find_by_id(_environment, 43)->selected = 1;
  assert(screen_mode_selected_count(_environment) == 2);
  environment_destroy(_environment, 1);
}

int test_screen_mode_selected_reset() {

  Environment *_environment = test_initialize_environment();
  assert(_environment->screenModes == NULL);
  assert(screen_mode_selected_count(_environment) == 0);
  screen_mode_selected_reset(_environment);
  assert(_environment->screenModes == NULL);
  assert(screen_mode_selected_count(_environment) == 0);
  environment_destroy(_environment, 1);

  _environment = test_initialize_environment();
  SCREEN_MODE_DEFINE(42, 0, 40, 25, 16, 8, 8, "first text");
  SCREEN_MODE_DEFINE(84, 0, 32, 20, 16, 8, 8, "second text");
  SCREEN_MODE_DEFINE(43, 1, 160, 200, 32, 8, 8, "first graphical");
  SCREEN_MODE_DEFINE(85, 1, 320, 400, 16, 8, 8, "second graphical");
  assert(_environment->screenModes != NULL);
  assert(screen_mode_selected_count(_environment) == 0);
  assert(screen_mode_find_by_id(_environment, 42) != NULL);
  screen_mode_find_by_id(_environment, 42)->selected = 1;
  assert(screen_mode_selected_count(_environment) == 1);
  assert(screen_mode_find_by_id(_environment, 43) != NULL);
  screen_mode_find_by_id(_environment, 43)->selected = 1;
  assert(screen_mode_selected_count(_environment) == 2);
  screen_mode_selected_reset(_environment);
  assert(_environment->screenModes != NULL);
  assert(screen_mode_selected_count(_environment) == 0);
  environment_destroy(_environment, 1);
}

int test_type_find() {

  Environment *environment = test_initialize_environment();
  assert(environment->types == NULL);
  assert(type_find(environment, "testtype") == NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->types = calloc(sizeof(Type), 1);
  environment->types->name = strdup("testtype");
  assert(type_find(environment, "testtype") != NULL);
  environment_destroy(environment, 1);
}

int test_field_find() {

  Environment *environment = test_initialize_environment();
  assert(field_find(NULL, "testfield") == NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->types = calloc(sizeof(Type), 1);
  environment->types->first = calloc(sizeof(Field), 1);
  environment->types->first->name = strdup("testfield");
  assert(field_find(environment->types, "testfield") != NULL);
  assert(field_find(environment->types, "testfield2") == NULL);
  environment_destroy(environment, 1);
}

int test_copper_list_find() {

  Environment *environment = test_initialize_environment();
  assert(environment->copperList == NULL);
  assert(copper_list_find(environment, "testcopper") == NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->copperList = calloc(sizeof(CopperList), 1);
  environment->copperList->name = strdup("testcopper");
  assert(copper_list_find(environment, "testcopper") != NULL);
  environment_destroy(environment, 1);
}

int test_check_datatype_limits() {

  Environment *environment = test_initialize_environment();
  assert(check_datatype_limits(VT_BYTE, 42) == 1);
  assert(check_datatype_limits(VT_BYTE, 250) == 1);
  assert(check_datatype_limits(VT_BYTE, 1000) == 0);
  assert(check_datatype_limits(VT_BYTE, -42) == 0);
  assert(check_datatype_limits(VT_BYTE, -250) == 0);
  assert(check_datatype_limits(VT_BYTE, -1000) == 0);
  assert(check_datatype_limits(VT_SBYTE, 42) == 1);
  assert(check_datatype_limits(VT_SBYTE, 250) == 0);
  assert(check_datatype_limits(VT_SBYTE, 1000) == 0);
  assert(check_datatype_limits(VT_SBYTE, -42) == 1);
  assert(check_datatype_limits(VT_SBYTE, -250) == 0);
  assert(check_datatype_limits(VT_SBYTE, -1000) == 0);

  environment_destroy(environment, 1);
}

int test_define_implicit_array_if_needed() {

  Environment *environment = test_initialize_environment();
  define_implicit_array_if_needed(environment, "test");
  assert(environment->arrayDimensions == 1);
  assert(environment->arrayDimensionsEach[0] == environment->defaultArraySize);
  assert(environment->currentArray != NULL);
  assert(strcmp(environment->currentArray->name, "test") == 0);
  assert(environment->currentArray->arrayType ==
         environment->defaultVariableType);
  environment_destroy(environment, 1);
}

int suite_language() {

  // screen_mode_find_by_suggestion
  test_screen_mode_find_by_suggestion();

  // screen_mode_find_by_id
  test_screen_mode_find_by_id();

  // screen_mode_selected_count
  test_screen_mode_selected_count();

  // screen_mode_selected_reset
  test_screen_mode_selected_reset();

  // type_find
  test_type_find();

  // field_find
  test_field_find();

  // copper_list_find
  test_copper_list_find();

  // check_datatype_limits
  test_check_datatype_limits();

  // define_implicit_array_if_needed
  test_define_implicit_array_if_needed();
}

#endif