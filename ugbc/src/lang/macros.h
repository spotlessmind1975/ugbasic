#ifndef __UGBASICMACROS__
#define __UGBASICMACROS__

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

#ifdef _DEBUG

/**
 * @brief Tracing macro (with a message and no parameter)
 *
 * This macro implements primitive call tracing during the execution
 * of compilation, recording entry into or passage through functions to
 * track the execution flow in a simple, lightweight manner. When the program
 * is not compiled in "DEBUG" mode, the macro expands into an empty statement
 * (a no-op), ensuring there is no impact on performance or the size of the
 * final binary.
 */

#define TRACE0(s) (void)printf("trace: %s\n", s);

/**
 * @brief Tracing macro (with a message and one parameter)
 *
 * This macro implements primitive call tracing during the execution
 * of compilation, recording entry into or passage through functions to
 * track the execution flow in a simple, lightweight manner. When the program
 * is not compiled in "DEBUG" mode, the macro expands into an empty statement
 * (a no-op), ensuring there is no impact on performance or the size of the
 * final binary.
 */

#define TRACE1(s, p1)                                                          \
  {                                                                            \
    char temporary[MAX_TEMPORARY_STORAGE];                                     \
    (void)sprintf(temporary, s, p1);                                           \
    TRACE0(temporary);                                                         \
  }

/**
 * @brief Tracing macro (with a message a two parameters)
 *
 * This macro implements primitive call tracing during the execution
 * of compilation, recording entry into or passage through functions to
 * track the execution flow in a simple, lightweight manner. When the program
 * is not compiled in "DEBUG" mode, the macro expands into an empty statement
 * (a no-op), ensuring there is no impact on performance or the size of the
 * final binary.
 */

#define TRACE2(s, p1, p2)                                                      \
  {                                                                            \
    char temporary[MAX_TEMPORARY_STORAGE];                                     \
    (void)sprintf(temporary, s, p1, p2);                                       \
    TRACE0(temporary);                                                         \
  }
#else
#define TRACE0(s) (void)s;
#define TRACE1(s, p1)                                                          \
  (void)s;                                                                     \
  (void)p1;
#define TRACE2(s, p1, p2)                                                      \
  (void)s;                                                                     \
  (void)p1;                                                                    \
  (void)p2;
#endif

/**
 * @brief Conditional macro for 1 bit data type
 */
#define VT_BW_1BIT(t, v) (((t) == (v)) ? 1 : 0)

/**
 * @brief Conditional macro for 8 bit data type
 */
#define VT_BW_8BIT(t, v) (((t) == (v)) ? 8 : 0)

/**
 * @brief Conditional macro for 16 bit data type
 */
#define VT_BW_16BIT(t, v) (((t) == (v)) ? 16 : 0)

/**
 * @brief Conditional macro for 24 bit data type
 */
#define VT_BW_24BIT(t, v) (((t) == (v)) ? 24 : 0)

/**
 * @brief Conditional macro for 32 bit data type
 */
#define VT_BW_32BIT(t, v) (((t) == (v)) ? 32 : 0)

/**
 * @brief Conditional macro for 40 bit data type
 */
#define VT_BW_40BIT(t, v) (((t) == (v)) ? 40 : 0)

/**
 * @brief Conditional macro for 64 bit data type
 */
#define VT_BW_64BIT(t, v) (((t) == (v)) ? 64 : 0)

/**
 * @brief Conditional macro for 80 bit data type
 */
#define VT_BW_80BIT(t, v) (((t) == (v)) ? 80 : 0)

/**
 * @brief Conditional macro for 128 bit data type
 */
#define VT_BW_128BIT(t, v) (((t) == (v)) ? 128 : 0)

/**
 * @brief Macro for bit calculation of any specific data type
 *
 * This macro determines the bit-width associated with a type identifier `t`
 * (such as `VT_*` codes/types) by summing the contributions from a series
 * of matching macros for 1-, 8-, 16-, and 32-bit widths.
 * Each line invokes a macro of the form `VT_BW_NBIT( t, VT_... )` (where `N`
 * represents the bit-width: `1`, `8`, `16`, or `32`), which returns the
 * bit-width if `t` matches that type, or `0` otherwise.
 * Types that are larger or otherwise unlisted are not included in the sum
 * and will result in `0`.
 */
#define VT_BITWIDTH(t)                                                         \
  (VT_BW_1BIT(t, VT_BIT) + VT_BW_8BIT(t, VT_CHAR) + VT_BW_8BIT(t, VT_BYTE) +   \
   VT_BW_8BIT(t, VT_SBYTE) + VT_BW_8BIT(t, VT_COLOR) +                         \
   VT_BW_8BIT(t, VT_THREAD) + VT_BW_16BIT(t, VT_WORD) +                        \
   VT_BW_16BIT(t, VT_SWORD) + VT_BW_16BIT(t, VT_ADDRESS) +                     \
   VT_BW_16BIT(t, VT_POSITION) + VT_BW_32BIT(t, VT_DWORD) +                    \
   VT_BW_32BIT(t, VT_SDWORD))

/**
 * @brief Calculate the optimal data type to store both given data type
 */
#define VT_MAX_BITWIDTH_TYPE(a, b)                                             \
  (((a == VT_FLOAT) || (b == VT_FLOAT))     ? (VT_FLOAT)                       \
   : ((a == VT_NUMBER) || (b == VT_NUMBER)) ? (VT_NUMBER)                      \
   : (VT_BITWIDTH(a) > VT_BITWIDTH(b))      ? (a)                              \
                                            : (b))

/**
 * @brief Calculate the optimal data type to store FLOAT data type
 */
#define VT_MAX_FLOAT_BITWIDTH_TYPE(a, b)                                       \
  ((VT_FLOAT_BITWIDTH(a) > VT_FLOAT_BITWIDTH(b)) ? (a) : (b))

/**
 * @brief Macro to retrieve the sign of the data type
 *
 * This macro checks whether a type identifier `t` corresponds to a signed type
 * (or one that is typically signed) within the `VT_*` set of types. It returns
 * a logical true value (`1` / non-zero) if `t` matches any of the listed types,
 * and false (`0`) otherwise. Unsigned types (such as `VT_BYTE`, `VT_WORD`,
 * `VT_DWORD`) or non-numeric/unlisted types will yield `0`.
 */
#define VT_SIGNED(t)                                                           \
  (((t) == VT_SBYTE) || ((t) == VT_SWORD) || ((t) == VT_SDWORD) ||             \
   ((t) == VT_POSITION) || ((t) == VT_FLOAT) || ((t) == VT_NUMBER))

/**
 * @brief Macro to convert a signed to unsigned datatype
 *
 * This macro maps a type identifier `t` (from the `VT_*` family) to its
 * unsigned counterpart if `t` is determined to be signed (according to
 * `VT_SIGNED( t )`); otherwise, it leaves `t` unchanged. Since only the
 * comparison corresponding to `t` yields a value other than `0`, the sum
 * returns the selected target type.
 */
#define VT_UNSIGN(t)                                                           \
  (VT_SIGNED(t) ? ((((t) == (VT_SBYTE)) ? VT_BYTE : 0) +                       \
                   (((t) == (VT_SWORD)) ? VT_WORD : 0) +                       \
                   (((t) == (VT_SDWORD)) ? VT_DWORD : 0) +                     \
                   (((t) == (VT_POSITION)) ? VT_WORD : 0) +                    \
                   (((t) == (VT_FLOAT)) ? VT_FLOAT : 0) +                      \
                   (((t) == (VT_NUMBER)) ? VT_NUMBER : 0))                     \
                : t)

/**
 * @brief Macro to convert a unsigned to signed datatype
 *
 * This macro maps a type identifier `t` (from the `VT_*` family) to its signed
 * counterpart if `t` is determined to be unsigned (according to `VT_SIGNED( t
 * )`); otherwise, it leaves `t` unchanged. Since only the comparison
 * corresponding to `t` yields a value other than `0`, the sum returns the
 * selected target type.
 */
#define VT_SIGN(t)                                                             \
  ((!VT_SIGNED(t)) ? ((((t) == (VT_BIT)) ? VT_BIT : 0) +                       \
                      (((t) == (VT_BYTE)) ? VT_SBYTE : 0) +                    \
                      (((t) == (VT_WORD)) ? VT_SWORD : 0) +                    \
                      (((t) == (VT_DWORD)) ? VT_SDWORD : 0) +                  \
                      (((t) == (VT_FLOAT)) ? VT_FLOAT : 0) +                   \
                      (((t) == (VT_POSITION)) ? VT_POSITION : 0) +             \
                      (((t) == (VT_ADDRESS)) ? VT_ADDRESS : 0) +               \
                      (((t) == (VT_COLOR)) ? VT_COLOR : 0))                    \
                   : t)

/**
 * @brief Macro to convert a 8 bit numeric constant to 2-complement form
 */
#define VT_SIGN_8BIT(v) (v < 0 ? (((~(unsigned char)(abs(v))) + 1)) : (v))

/**
 * @brief Macro to convert a 16 bit numeric constant to 2-complement form
 */
#define VT_SIGN_16BIT(v) (v < 0 ? (((~(unsigned short)(abs(v))) + 1)) : (v))

/**
 * @brief Macro to convert a 32 bit numeric constant to 2-complement form
 */
#define VT_SIGN_32BIT(v) (v < 0 ? ((~((unsigned int)(abs(v))) + 1)) : (v))

/**
 * @brief Macro to extend a 8 bit numeric constant to a signed form
 */
#define VT_ESIGN_8BIT(t, v) (VT_SIGNED(t) ? VT_SIGN_8BIT(v) : (v))

/**
 * @brief Macro to extend a 16 bit numeric constant to a signed form
 */
#define VT_ESIGN_16BIT(t, v) (VT_SIGNED(t) ? VT_SIGN_16BIT(v) : (v))

/**
 * @brief Macro to extend a 32 bit numeric constant to a signed form
 */
#define VT_ESIGN_32BIT(t, v) (VT_SIGNED(t) ? VT_SIGN_32BIT(v) : (v))

/**
 * @brief Macro to convert a 8 bit numeric constant to 1-complement form
 */
#define VT_USIGN_8BIT(v)                                                       \
  (char)((v & 0x80) ? -(((~((unsigned char)v))) + 1) : (v))

/**
 * @brief Macro to convert a 16 bit numeric constant to 1-complement form
 */
#define VT_USIGN_16BIT(v)                                                      \
  (short)((v & 0x8000) ? -(((~((unsigned short)v))) + 1) : (v))

/**
 * @brief Macro to convert a 32 bit numeric constant to 1-complement form
 */
#define VT_USIGN_32BIT(v)                                                      \
  (int)((v & 0x80000000) ? -(((~((unsigned int)v))) + 1) : (v))

/**
 * @brief Macro to compress a 8 bit numeric constant to a unsigned form
 */
#define VT_UNSIGN_8BIT(t, v) (VT_SIGNED(t) ? VT_USIGN_8BIT(v) : (v))

/**
 * @brief Macro to compress a 16 bit numeric constant to a unsigned form
 */
#define VT_UNSIGN_16BIT(t, v) (VT_SIGNED(t) ? VT_USIGN_16BIT(v) : (v))

/**
 * @brief Macro to compress a 32 bit numeric constant to a unsigned form
 */
#define VT_UNSIGN_32BIT(t, v) (VT_SIGNED(t) ? VT_USIGN_32BIT(v) : (v))

/**
 * @brief Conditional macro for 2 power-of-2 / shifting
 */
#define VT_POW2_2(t, v) (((t) == (v)) ? 2 : 0)

/**
 * @brief Conditional macro for 3 power-of-2 / shifting
 */
#define VT_POW2_3(t, v) (((t) == (v)) ? 3 : 0)

/**
 * @brief Conditional macro for 4 power-of-2 / shifting
 */
#define VT_POW2_4(t, v) (((t) == (v)) ? 4 : 0)

/**
 * @brief Calculate an optimal shift value
 *
 * This macro calculates a shift value—or a representative number of bits—based
 * on a given size or value `s`. It uses the base-2 logarithm (`log2(s)`) for
 * cases where `s` is less than or equal to `2`, and `log2(s) + 1` for values
 * ​​greater than `2`.
 */
#define VT_OPTIMAL_SHIFT(s) ((s <= 2) ? (log2(s)) : (log2(s) + 1))

/**
 * @brief Conditional macro to represent a value
 */
#define VT_VALUE(v, t, d) ((v == t) ? d : 0)

/**
 * @brief Macro to calculate the minimum value for a given data type
 */
#define VT_MIN(t)                                                              \
  (VT_VALUE(t, VT_BYTE, 0x00) + VT_VALUE(t, VT_SBYTE, 0x80) +                  \
   VT_VALUE(t, VT_WORD, 0x0000) + VT_VALUE(t, VT_SWORD, 0x8000) +              \
   VT_VALUE(t, VT_DWORD, 0x00000000) + VT_VALUE(t, VT_DWORD, 0x80000000))

/**
 * @brief Macro to calculate the maximum value for a given data type
 */
#define VT_MAX(t)                                                              \
  (VT_VALUE(t, VT_BYTE, 0xff) + VT_VALUE(t, VT_SBYTE, 0x7f) +                  \
   VT_VALUE(t, VT_WORD, 0xffff) + VT_VALUE(t, VT_SWORD, 0x7fff) +              \
   VT_VALUE(t, VT_DWORD, 0xffffffff) + VT_VALUE(t, VT_DWORD, 0x7fffffff))

/**
 * @brief Macro to understand if the data type can be directly assigned
 */
#define VT_DIRECT_ASSIGN(t)                                                    \
  ((t == VT_BUFFER) + (t == VT_IMAGE) + (t == VT_IMAGES) + (t == VT_TILESET) + \
   (t == VT_SEQUENCE) + (t == VT_MOVIE) + (t == VT_MUSIC) +                    \
   (t == VT_TILEMAP) + (t == VT_DOJOKA) + (t == VT_TYPE) +                     \
   (t == VT_COMPILED_IMAGE) + (t == VT_COMPILED_IMAGES) +                      \
   (t == VT_COMPILED_SEQUENCE) + (t == VT_SAMPLES))

/**
 * @brief Macro to calculate the milliseconds for each VBL tick
 */
#define MS_PER_TICK_FOR_VOS(vos)                                               \
  ((vos == VOS_NONE) * 20 + (vos == VOS_PAL) * 20 + (vos == VOS_NTSC) * 16)

/**
 * @brief Macro to define a memory area
 */
#define MEMORY_AREA_DEFINE(_type, _start, _end)                                \
  {                                                                            \
    MemoryArea *memoryArea = malloc(sizeof(MemoryArea));                       \
    memset(memoryArea, 0, sizeof(MemoryArea));                                 \
    memoryArea->id = UNIQUE_ID;                                                \
    memoryArea->start = _start;                                                \
    memoryArea->current = _start;                                              \
    memoryArea->end = _end;                                                    \
    memoryArea->size = (_end - _start);                                        \
    memoryArea->type = _type;                                                  \
    memoryArea->next = NULL;                                                   \
    MemoryArea *last = _environment->memoryAreas;                              \
    if (last) {                                                                \
      while (last->next) {                                                     \
        last = last->next;                                                     \
      }                                                                        \
      last->next = memoryArea;                                                 \
    } else {                                                                   \
      _environment->memoryAreas = memoryArea;                                  \
    }                                                                          \
  }

/**
 * @brief Macro to define a screen mode.
 */
#define SCREEN_MODE_DEFINE(_id, _bitmap, _width, _height, _colors,             \
                           _tile_width, _tile_height, _description)            \
  {                                                                            \
    ScreenMode *screenMode = malloc(sizeof(ScreenMode));                       \
    memset(screenMode, 0, sizeof(ScreenMode));                                 \
    screenMode->bitmap = _bitmap;                                              \
    screenMode->id = _id;                                                      \
    screenMode->width = _width;                                                \
    screenMode->height = _height;                                              \
    screenMode->colors = _colors;                                              \
    screenMode->tileWidth = _tile_width;                                       \
    screenMode->tileHeight = _tile_height;                                     \
    screenMode->score = 0;                                                     \
    screenMode->description = strdup(_description);                            \
    screenMode->next = NULL;                                                   \
    ScreenMode *last = _environment->screenModes;                              \
    if (last) {                                                                \
      while (last->next) {                                                     \
        last = last->next;                                                     \
      }                                                                        \
      last->next = screenMode;                                                 \
    } else {                                                                   \
      _environment->screenModes = screenMode;                                  \
    }                                                                          \
  }

/**
 * @brief Macro to generate unique ID
 *
 * This macro generates a unique, sequential numeric identifier during
 * compilation and the internal execution. This macro is useful when creating
 * names, labels, temporary variables, or internal references that must not
 * collide with one another. Note that the value is incremented first and then
 * used within the expression, to avoid the generation of 0 value.
 */
#define UNIQUE_ID ++((struct _Environment *)_environment)->uniqueId

/**
 * @brief Macro to generate unique ID for resources
 *
 * This macro generates a unique, sequential numeric identifier during
 * compilation and the internal execution. This macro is useful when creating
 * names, labels, temporary variables, or internal references that must not
 * collide with one another. Note that the value is incremented first and then
 * used within the expression, to avoid the generation of 0 value.
 */
#define UNIQUE_RESOURCE_ID                                                     \
  ++((struct _Environment *)_environment)->uniqueResourceId

/**
 * @brief Macro to generate label
 *
 * This macro generates a unique, sequential label.
 */
#define MAKE_LABEL                                                             \
  char label[32];                                                              \
  sprintf(label, "_label%d", UNIQUE_ID);

/**
 * @brief Macro to check if the value is a valid multiplicator
 */
#define CHECK_POWEROF2_INVALID_MULTIPLACTOR2(value)                            \
  if (log2(value) != (int)log2(value)) {                                       \
    CRITICAL_INVALID_MULTIPLICATOR2(value);                                    \
  }

/**
 * @brief Macro to check if the value is not zero.
 */
#define CHECK_NOTZERO_DIVISION_BY_ZERO(value)                                  \
  if (value == 0) {                                                            \
    CRITICAL_DIVISION_BY_ZERO();                                               \
  }

/**
 * @brief Macro to compose a "full note" starting from note and octave
 */
#define IMF_NOTE(o, n) ((o) * IMF_NOTE_COUNT + (n))

#if defined(_DEBUG)

/**
 * @brief Macro to generate a CRITICAL message without parameters.
 */
#define CRITICAL(s)                                                            \
  {                                                                            \
    char errorMessage[MAX_TEMPORARY_STORAGE * 10];                             \
    sprintf(errorMessage, "%s FILE: %s LINE: %d", s, __FILE__, __LINE__);      \
    target_cleanup(((struct _Environment *)_environment));                     \
    yyerror(NULL, errorMessage);                                               \
  }

/**
 * @brief Macro to generate a CRITICAL message with one (string) parameter.
 */
#define CRITICAL2(s, v)                                                        \
  {                                                                            \
    char errorMessage[MAX_TEMPORARY_STORAGE * 10];                             \
    sprintf(errorMessage, "%s (%s) FILE: %s LINE: %d", s, v, __FILE__,         \
            __LINE__);                                                         \
    target_cleanup(((struct _Environment *)_environment));                     \
    yyerror(NULL, errorMessage);                                               \
  }

/**
 * @brief Macro to generate a CRITICAL message with one (integer) parameter.
 */
#define CRITICAL2i(s, v)                                                       \
  {                                                                            \
    char errorMessage[MAX_TEMPORARY_STORAGE * 10];                             \
    sprintf(errorMessage, "%s (%d) FILE: %s LINE: %d", s, v, __FILE__,         \
            __LINE__);                                                         \
    target_cleanup(((struct _Environment *)_environment));                     \
    yyerror(NULL, errorMessage);                                               \
  }

/**
 * @brief Macro to generate a CRITICAL message with two (string) parameters.
 */
#define CRITICAL3(s, v1, v2)                                                   \
  {                                                                            \
    char errorMessage[MAX_TEMPORARY_STORAGE * 10];                             \
    sprintf(errorMessage, "%s (%s, %s) FILE: %s LINE: %d", s, v1, v2,          \
            __FILE__, __LINE__);                                               \
    target_cleanup(((struct _Environment *)_environment));                     \
    yyerror(NULL, errorMessage);                                               \
  }

/**
 * @brief Macro to generate a CRITICAL message with two parameters, one string
 * and one integer.
 */
#define CRITICAL3i(s, v1, v2)                                                  \
  {                                                                            \
    char errorMessage[MAX_TEMPORARY_STORAGE * 10];                             \
    sprintf(errorMessage, "%s (%s, %d) FILE: %s LINE: %d", s, v1, v2,          \
            __FILE__, __LINE__);                                               \
    target_cleanup(((struct _Environment *)_environment));                     \
    yyerror(NULL, errorMessage);                                               \
  }

/**
 * @brief Macro to generate a CRITICAL message with two integer parameters.
 */
#define CRITICAL3ii(s, v1, v2)                                                 \
  {                                                                            \
    char errorMessage[MAX_TEMPORARY_STORAGE * 10];                             \
    sprintf(errorMessage, "%s (%d, %d) FILE: %s LINE: %d", s, v1, v2,          \
            __FILE__, __LINE__);                                               \
    target_cleanup(((struct _Environment *)_environment));                     \
    yyerror(NULL, errorMessage);                                               \
  }

/**
 * @brief Macro to generate a CRITICAL message with three parameters, one string
 * and two integer parameters.
 */
#define CRITICAL4si(s, v, d1, d2)                                              \
  {                                                                            \
    char errorMessage[MAX_TEMPORARY_STORAGE * 10];                             \
    sprintf(errorMessage, "%s (%s, %d, %d) FILE: %s LINE: %d", s, v, d1, d2,   \
            __FILE__, __LINE__);                                               \
    target_cleanup(((struct _Environment *)_environment));                     \
    yyerror(NULL, errorMessage);                                               \
  }

#else
#define CRITICAL(s)                                                            \
  {                                                                            \
    char errorMessage[MAX_TEMPORARY_STORAGE * 10];                             \
    sprintf(errorMessage, "%s", s);                                            \
    target_cleanup(((struct _Environment *)_environment));                     \
    yyerror(NULL, errorMessage);                                               \
  }
#define CRITICAL2(s, v)                                                        \
  {                                                                            \
    char errorMessage[MAX_TEMPORARY_STORAGE * 10];                             \
    sprintf(errorMessage, "%s (%s)", s, v);                                    \
    target_cleanup(((struct _Environment *)_environment));                     \
    yyerror(NULL, errorMessage);                                               \
  }
#define CRITICAL2i(s, v)                                                       \
  {                                                                            \
    char errorMessage[MAX_TEMPORARY_STORAGE * 10];                             \
    sprintf(errorMessage, "%s (%d)", s, v);                                    \
    target_cleanup(((struct _Environment *)_environment));                     \
    yyerror(NULL, errorMessage);                                               \
  }
#define CRITICAL3(s, v1, v2)                                                   \
  {                                                                            \
    char errorMessage[MAX_TEMPORARY_STORAGE * 10];                             \
    sprintf(errorMessage, "%s (%s, %s)", s, v1, v2);                           \
    target_cleanup(((struct _Environment *)_environment));                     \
    yyerror(NULL, errorMessage);                                               \
  }
#define CRITICAL3i(s, v1, v2)                                                  \
  {                                                                            \
    char errorMessage[MAX_TEMPORARY_STORAGE * 10];                             \
    sprintf(errorMessage, "%s (%s, %d)", s, v1, v2);                           \
    target_cleanup(((struct _Environment *)_environment));                     \
    yyerror(NULL, errorMessage);                                               \
  }
#define CRITICAL3ii(s, v1, v2)                                                 \
  {                                                                            \
    char errorMessage[MAX_TEMPORARY_STORAGE * 10];                             \
    sprintf(errorMessage, "%s (%d, %d)", s, v1, v2);                           \
    target_cleanup(((struct _Environment *)_environment));                     \
    yyerror(NULL, errorMessage);                                               \
  }
#define CRITICAL4si(s, v, d1, d2)                                              \
  {                                                                            \
    char errorMessage[MAX_TEMPORARY_STORAGE * 10];                             \
    sprintf(errorMessage, "%s (%s, %d, %d)", s, v, d1, d2);                    \
    target_cleanup(((struct _Environment *)_environment));                     \
    yyerror(NULL, errorMessage);                                               \
  }
#endif

/**
 * @brief Macro to generate a CRITICAL message during build without parameters.
 */
#define CRITICALB(s)                                                           \
  fprintf(stderr, "CRITICAL ERROR during building of %s:\n\t%s\n",             \
          ((struct _Environment *)_environment)->sourceFileName, s);           \
  target_cleanup(((struct _Environment *)_environment));                       \
  exit(EXIT_FAILURE);

/**
 * @brief Macro to generate a CRITICAL message during build with a string
 * parameter.
 */
#define CRITICALB2(s, v)                                                       \
  fprintf(stderr, "CRITICAL ERROR during building of %s:\n\t%s (%s)\n",        \
          ((struct _Environment *)_environment)->sourceFileName, s, v);        \
  target_cleanup(((struct _Environment *)_environment));                       \
  exit(EXIT_FAILURE);

/**
 * @brief Macro to generate a CRITICAL message during build with an integer
 * parameter.
 */
#define CRITICALB2i(s, v)                                                      \
  fprintf(stderr, "CRITICAL ERROR during building of %s:\n\t%s (%d)\n",        \
          ((struct _Environment *)_environment)->sourceFileName, s, v);        \
  target_cleanup(((struct _Environment *)_environment));                       \
  exit(EXIT_FAILURE);

/**
 * @brief Macro to generate a CRITICAL message during build with two string
 * parameter.
 */
#define CRITICALB3(s, v1, v2)                                                  \
  fprintf(stderr, "CRITICAL ERROR during building of %s:\n\t%s (%s, %s)\n",    \
          ((struct _Environment *)_environment)->sourceFileName, s, v1, v2);   \
  target_cleanup(((struct _Environment *)_environment));                       \
  exit(EXIT_FAILURE);

/**
 * @brief Macro to generate a CRITICAL message during build with two integer
 * parameter.
 */
#define CRITICALB3i(s, v1, v2)                                                 \
  fprintf(stderr, "CRITICAL ERROR during building of %s:\n\t%s (%s, %d)\n",    \
          ((struct _Environment *)_environment)->sourceFileName, s, v1, v2);   \
  target_cleanup(((struct _Environment *)_environment));                       \
  exit(EXIT_FAILURE);

/**
 * @brief Macro to generate a CRITICAL message during build with one string and
 * two integer parameter.
 */
#define CRITICALB4si(s, v, d1, d2)                                             \
  fprintf(                                                                     \
      stderr, "CRITICAL ERROR during building of %s:\n\t%s (%s, %d, %d)\n",    \
      ((struct _Environment *)_environment)->sourceFileName, s, v, d1, d2);    \
  target_cleanup(((struct _Environment *)_environment));                       \
  exit(EXIT_FAILURE);

/**
 * @brief Macro to generate a WARNING message without parameters.
 */
#define WARNING(s)                                                             \
  if (((struct _Environment *)_environment)->warningsEnabled) {                \
    yywarning(_environment, s);                                                \
  }

/**
 * @brief Macro to generate a WARNING message with one string parameter.
 */
#define WARNING2(s, v)                                                         \
  if (((struct _Environment *)_environment)->warningsEnabled) {                \
    char message[MAX_TEMPORARY_STORAGE];                                       \
    sprintf(message, "%s %s", s, v);                                           \
    yywarning(_environment, message);                                          \
  }

/**
 * @brief Macro to generate a WARNING message with one integer parameter.
 */
#define WARNING2i(s, v)                                                        \
  if (((struct _Environment *)_environment)->warningsEnabled) {                \
    char message[MAX_TEMPORARY_STORAGE];                                       \
    sprintf(message, "%s %i", s, v);                                           \
    yywarning(_environment, message);                                          \
  }

/**
 * @brief Macro to generate a WARNING message with two string parameters.
 */
#define WARNING3(s, v1, v2)                                                    \
  if (((struct _Environment *)_environment)->warningsEnabled) {                \
    char message[MAX_TEMPORARY_STORAGE];                                       \
    sprintf(message, "%s %s %s", s, v1, v2);                                   \
    yywarning(_environment, message);                                          \
  }

/**
 * @brief Macro to output a (tabbed) line with no parameters and an optional new
 * line.
 */
#define outline0n(n, s, r)                                                     \
  {                                                                            \
    int outsi;                                                                 \
    for (outsi = 0; outsi < n; ++outsi)                                        \
      buffered_fputs(((Environment *)_environment), "\t",                      \
                     ((Environment *)_environment)->asmFile);                  \
    if (((Environment *)_environment)->emptyProcedure) {                       \
      buffered_fputs(((Environment *)_environment),                            \
                     "\t; (excluded by ON target) : ",                         \
                     ((Environment *)_environment)->asmFile);                  \
    }                                                                          \
    buffered_fputs(((Environment *)_environment), s,                           \
                   ((Environment *)_environment)->asmFile);                    \
    if (r) {                                                                   \
      buffered_fputs(((Environment *)_environment), "\n",                      \
                     ((Environment *)_environment)->asmFile);                  \
      if (!((Environment *)_environment)->emptyProcedure) {                    \
        ((Environment *)_environment)->producedAssemblyLines +=                \
            assembly_line_is_a_comment(s) ? 0 : 1;                             \
      }                                                                        \
    }                                                                          \
  }

/**
 * @brief Macro to output a (tabbed) line with one parameter and an optional new
 * line.
 */
#define outline1n(n, s, a, r)                                                  \
  {                                                                            \
    int outsi;                                                                 \
    for (outsi = 0; outsi < n; ++outsi)                                        \
      buffered_fputs(((Environment *)_environment), "\t",                      \
                     ((Environment *)_environment)->asmFile);                  \
    if (((Environment *)_environment)->emptyProcedure) {                       \
      buffered_fputs(((Environment *)_environment),                            \
                     "\t; (excluded by ON target) : ",                         \
                     ((Environment *)_environment)->asmFile);                  \
    }                                                                          \
    buffered_fprintf(((Environment *)_environment),                            \
                     ((Environment *)_environment)->asmFile, s, a);            \
    if (r) {                                                                   \
      buffered_fputs(((Environment *)_environment), "\n",                      \
                     ((Environment *)_environment)->asmFile);                  \
      if (!((Environment *)_environment)->emptyProcedure) {                    \
        ((Environment *)_environment)->producedAssemblyLines +=                \
            assembly_line_is_a_comment(s) ? 0 : 1;                             \
      }                                                                        \
    }                                                                          \
  }

/**
 * @brief Macro to output a (tabbed) line with two parameters and an optional
 * new line.
 */
#define outline2n(n, s, a, b, r)                                               \
  {                                                                            \
    int outsi;                                                                 \
    for (outsi = 0; outsi < n; ++outsi)                                        \
      buffered_fputs(((Environment *)_environment), "\t",                      \
                     ((Environment *)_environment)->asmFile);                  \
    if (((Environment *)_environment)->emptyProcedure) {                       \
      buffered_fputs(((Environment *)_environment),                            \
                     "\t; (excluded by ON target) : ",                         \
                     ((Environment *)_environment)->asmFile);                  \
    }                                                                          \
    buffered_fprintf(((Environment *)_environment),                            \
                     ((Environment *)_environment)->asmFile, s, a, b);         \
    if (r) {                                                                   \
      buffered_fputs(((Environment *)_environment), "\n",                      \
                     ((Environment *)_environment)->asmFile);                  \
      if (!((Environment *)_environment)->emptyProcedure) {                    \
        ((Environment *)_environment)->producedAssemblyLines +=                \
            assembly_line_is_a_comment(s) ? 0 : 1;                             \
      }                                                                        \
    }                                                                          \
  }

/**
 * @brief Macro to output a (tabbed) line with three parameters and an optional
 * new line.
 */
#define outline3n(n, s, a, b, c, r)                                            \
  {                                                                            \
    int outsi;                                                                 \
    for (outsi = 0; outsi < n; ++outsi)                                        \
      buffered_fputs(((Environment *)_environment), "\t",                      \
                     ((Environment *)_environment)->asmFile);                  \
    if (((Environment *)_environment)->emptyProcedure) {                       \
      buffered_fputs(((Environment *)_environment),                            \
                     "\t; (excluded by ON target) : ",                         \
                     ((Environment *)_environment)->asmFile);                  \
    }                                                                          \
    buffered_fprintf(((Environment *)_environment),                            \
                     ((Environment *)_environment)->asmFile, s, a, b, c);      \
    if (r) {                                                                   \
      buffered_fputs(((Environment *)_environment), "\n",                      \
                     ((Environment *)_environment)->asmFile);                  \
      if (!((Environment *)_environment)->emptyProcedure) {                    \
        ((Environment *)_environment)->producedAssemblyLines +=                \
            assembly_line_is_a_comment(s) ? 0 : 1;                             \
      }                                                                        \
    }                                                                          \
  }

/**
 * @brief Macro to output a (tabbed) line with four parameters and an optional
 * new line.
 */
#define outline4n(n, s, a, b, c, d, r)                                         \
  {                                                                            \
    int outsi;                                                                 \
    for (outsi = 0; outsi < n; ++outsi)                                        \
      buffered_fputs(((Environment *)_environment), "\t",                      \
                     ((Environment *)_environment)->asmFile);                  \
    if (((Environment *)_environment)->emptyProcedure) {                       \
      buffered_fputs(((Environment *)_environment),                            \
                     "\t; (excluded by ON target) : ",                         \
                     ((Environment *)_environment)->asmFile);                  \
    }                                                                          \
    buffered_fprintf(((Environment *)_environment),                            \
                     ((Environment *)_environment)->asmFile, s, a, b, c, d);   \
    if (r) {                                                                   \
      buffered_fputs(((Environment *)_environment), "\n",                      \
                     ((Environment *)_environment)->asmFile);                  \
      if (!((Environment *)_environment)->emptyProcedure) {                    \
        ((Environment *)_environment)->producedAssemblyLines +=                \
            assembly_line_is_a_comment(s) ? 0 : 1;                             \
      }                                                                        \
    }                                                                          \
  }

/**
 * @brief Macro to output a (tabbed) line with five parameters and an optional
 * new line.
 */
#define outline5n(n, s, a, b, c, d, e, r)                                      \
  {                                                                            \
    int outsi;                                                                 \
    for (outsi = 0; outsi < n; ++outsi)                                        \
      buffered_fputs(((Environment *)_environment), "\t",                      \
                     ((Environment *)_environment)->asmFile);                  \
    if (((Environment *)_environment)->emptyProcedure) {                       \
      buffered_fputs(((Environment *)_environment),                            \
                     "\t; (excluded by ON target) : ",                         \
                     ((Environment *)_environment)->asmFile);                  \
    }                                                                          \
    buffered_fprintf(((Environment *)_environment),                            \
                     ((Environment *)_environment)->asmFile, s, a, b, c, d,    \
                     e);                                                       \
    if (r) {                                                                   \
      buffered_fputs(((Environment *)_environment), "\n",                      \
                     ((Environment *)_environment)->asmFile);                  \
      if (!((Environment *)_environment)->emptyProcedure) {                    \
        ((Environment *)_environment)->producedAssemblyLines +=                \
            assembly_line_is_a_comment(s) ? 0 : 1;                             \
      }                                                                        \
    }                                                                          \
  }

/**
 * @brief Macro to output a (tabbed) line with six parameters and an optional
 * new line.
 */
#define outline6n(n, s, a, b, c, d, e, f, r)                                   \
  {                                                                            \
    int outsi;                                                                 \
    for (outsi = 0; outsi < n; ++outsi)                                        \
      buffered_fputs(((Environment *)_environment), "\t",                      \
                     ((Environment *)_environment)->asmFile);                  \
    if (((Environment *)_environment)->emptyProcedure) {                       \
      buffered_fputs(((Environment *)_environment),                            \
                     "\t; (excluded by ON target) : ",                         \
                     ((Environment *)_environment)->asmFile);                  \
    }                                                                          \
    buffered_fprintf(((Environment *)_environment),                            \
                     ((Environment *)_environment)->asmFile, s, a, b, c, d, e, \
                     f);                                                       \
    if (r) {                                                                   \
      buffered_fputs(((Environment *)_environment), "\n",                      \
                     ((Environment *)_environment)->asmFile);                  \
      if (!((Environment *)_environment)->emptyProcedure) {                    \
        ((Environment *)_environment)->producedAssemblyLines +=                \
            assembly_line_is_a_comment(s) ? 0 : 1;                             \
      }                                                                        \
    }                                                                          \
  }

/**
 * @brief Macro to output a (tabbed) line with zero parameters and an optional
 * new line on linker's configuration.
 */
#define cfgline0n(n, s, r)                                                     \
  {                                                                            \
    int outsi;                                                                 \
    for (outsi = 0; outsi < n; ++outsi)                                        \
      fputs("\t", ((Environment *)_environment)->configurationFile);           \
    fputs(s, ((Environment *)_environment)->configurationFile);                \
    if (r)                                                                     \
      fputs("\n", ((Environment *)_environment)->configurationFile);           \
  }

/**
 * @brief Macro to output a (tabbed) line with one parameter and an optional new
 * line on linker's configuration.
 */
#define cfgline1n(n, s, a, r)                                                  \
  {                                                                            \
    int outsi;                                                                 \
    for (outsi = 0; outsi < n; ++outsi)                                        \
      fputs("\t", ((Environment *)_environment)->configurationFile);           \
    fprintf(((Environment *)_environment)->configurationFile, s, a);           \
    if (r)                                                                     \
      fputs("\n", ((Environment *)_environment)->configurationFile);           \
  }

/**
 * @brief Macro to output a (tabbed) line with two parameters and an optional
 * new line on linker's configuration.
 */
#define cfgline2n(n, s, a, b, r)                                               \
  {                                                                            \
    int outsi;                                                                 \
    for (outsi = 0; outsi < n; ++outsi)                                        \
      fputs("\t", ((Environment *)_environment)->configurationFile);           \
    fprintf(((Environment *)_environment)->configurationFile, s, a, b);        \
    if (r)                                                                     \
      fputs("\n", ((Environment *)_environment)->configurationFile);           \
  }

/**
 * @brief Macro to output a (tabbed) line with three parameters and an optional
 * new line on linker's configuration.
 */
#define cfgline3n(n, s, a, b, c, r)                                            \
  {                                                                            \
    int outsi;                                                                 \
    for (outsi = 0; outsi < n; ++outsi)                                        \
      fputs("\t", ((Environment *)_environment)->configurationFile);           \
    fprintf(((Environment *)_environment)->configurationFile, s, a, b, c);     \
    if (r)                                                                     \
      fputs("\n", ((Environment *)_environment)->configurationFile);           \
  }

/**
 * @brief Macro to output a (tabbed) line with four parameters and an optional
 * new line on linker's configuration.
 */
#define cfgline4n(n, s, a, b, c, d, r)                                         \
  {                                                                            \
    int outsi;                                                                 \
    for (outsi = 0; outsi < n; ++outsi)                                        \
      fputs("\t", ((Environment *)_environment)->configurationFile);           \
    fprintf(((Environment *)_environment)->configurationFile, s, a, b, c, d);  \
    if (r)                                                                     \
      fputs("\n", ((Environment *)_environment)->configurationFile);           \
  }

/**
 * @brief Macro to output a (tabbed) line with five parameters and an optional
 * new line on linker's configuration.
 */
#define cfgline5n(n, s, a, b, c, d, e, r)                                      \
  {                                                                            \
    int outsi;                                                                 \
    for (outsi = 0; outsi < n; ++outsi)                                        \
      fputs("\t", ((Environment *)_environment)->configurationFile);           \
    fprintf(((Environment *)_environment)->configurationFile, s, a, b, c, d,   \
            e);                                                                \
    if (r)                                                                     \
      fputs("\n", ((Environment *)_environment)->configurationFile);           \
  }

/**
 * @brief Macro to output an entire file directly.
 */
#define outfile0(f)                                                            \
  {                                                                            \
    FILE *fh = fopen(f, "rt");                                                 \
    if (fh) {                                                                  \
      char line[MAX_TEMPORARY_STORAGE];                                        \
      while (!feof(fh)) {                                                      \
        if (fgets(line, MAX_TEMPORARY_STORAGE, fh)) {                          \
          buffered_fputs(((Environment *)_environment), line,                  \
                         ((Environment *)_environment)->asmFile);              \
          ((Environment *)_environment)->producedAssemblyLines +=              \
              assembly_line_is_a_comment(line) ? 0 : 1;                        \
        }                                                                      \
      }                                                                        \
      fclose(fh);                                                              \
      buffered_fputs(((Environment *)_environment), "\n",                      \
                     ((Environment *)_environment)->asmFile);                  \
    } else {                                                                   \
      CRITICAL2("Unable to include ugbasic system file", f);                   \
    }                                                                          \
  }

/**
 * @brief Macro to output an embedded file directly.
 */
#define outembedded0(e)                                                        \
  {                                                                            \
    char *parsed = malloc((8 * e##_len) + 1);                                  \
    memset(parsed, 0, (8 * e##_len) + 1);                                      \
    char *tmp = malloc(e##_len + 1);                                           \
    memset(tmp, 0, e##_len + 1);                                               \
    memcpy(tmp, e, e##_len);                                                   \
    char *line = strtok(tmp, "\x0a");                                          \
    while (line) {                                                             \
      _environment->embedResult.line = line;                                   \
      _environment->embedResult.conditional = 0;                               \
      _environment->embedResult.lineCount = 0;                                 \
      embed_scan_string(line);                                                 \
      embedparse(_environment);                                                \
      if (!_environment->embedResult.conditional) {                            \
        int i;                                                                 \
        for (i = 0; i < _environment->embedResult.current; ++i) {              \
          if (_environment->embedResult.excluded[i])                           \
            break;                                                             \
        }                                                                      \
        if (i >= _environment->embedResult.current) {                          \
          if (_environment->embedResult.lineCount) {                           \
            int j = 0;                                                         \
            for (j = 0; j < _environment->embedResult.lineCount; ++j) {        \
              strcat(parsed, _environment->embedResult.lines[j]);              \
              strcat(parsed, "\x0a");                                          \
              ((Environment *)_environment)->producedAssemblyLines +=          \
                  assembly_line_is_a_comment(                                  \
                      _environment->embedResult.lines[j])                      \
                      ? 0                                                      \
                      : 1;                                                     \
            }                                                                  \
          } else {                                                             \
            strcat(parsed, line);                                              \
            strcat(parsed, "\x0a");                                            \
            ((Environment *)_environment)->producedAssemblyLines +=            \
                assembly_line_is_a_comment(line) ? 0 : 1;                      \
          }                                                                    \
        }                                                                      \
      }                                                                        \
      line = strtok(NULL, "\x0a");                                             \
    }                                                                          \
    if (_environment->embedResult.current > 0) {                               \
      CRITICAL_UNCLOSED_EMBEDDED_ESCAPE_SEQUENCE(#e);                          \
    }                                                                          \
    free(tmp);                                                                 \
    if (strlen(parsed)) {                                                      \
      buffered_fwrite(((Environment *)_environment), parsed,                   \
                      strlen(parsed) - 1, 1,                                   \
                      ((Environment *)_environment)->asmFile);                 \
      buffered_fputs(((Environment *)_environment), "\n",                      \
                     ((Environment *)_environment)->asmFile);                  \
    }                                                                          \
    free(parsed);                                                              \
  }

/**
 * @brief Macro to defer the output of an embedded file.
 */
#define outembeddeddef0(e)                                                     \
  {                                                                            \
    int deferredIndex = 0;                                                     \
                                                                               \
    for (deferredIndex = 0; deferredIndex < MAX_TEMPORARY_STORAGE;             \
         ++deferredIndex) {                                                    \
      if (!_environment->deferredEmbedded[deferredIndex]) {                    \
        break;                                                                 \
      }                                                                        \
    }                                                                          \
                                                                               \
    char *tmp = malloc(e##_len + 1);                                           \
    memset(tmp, 0, e##_len + 1);                                               \
    memcpy(tmp, e, e##_len);                                                   \
                                                                               \
    _environment->deferredEmbedded[deferredIndex] = tmp;                       \
    _environment->deferredEmbeddedSize[deferredIndex] = e##_len;               \
  }

/**
 * @brief Macro to output a line without parameter on informational file.
 */
#define adiline0(s)                                                            \
  if (((Environment *)_environment)->additionalInfoFile) {                     \
    fprintf(((Environment *)_environment)->additionalInfoFile, s);             \
    fprintf(((Environment *)_environment)->additionalInfoFile, "\n");          \
  }

/**
 * @brief Macro to output a line with one parameter on informational file.
 */
#define adiline1(s, a)                                                         \
  if (((Environment *)_environment)->additionalInfoFile) {                     \
    fprintf(((Environment *)_environment)->additionalInfoFile, s, a);          \
    fprintf(((Environment *)_environment)->additionalInfoFile, "\n");          \
  }

/**
 * @brief Macro to output a line with two parameters on informational file.
 */
#define adiline2(s, a, b)                                                      \
  if (((Environment *)_environment)->additionalInfoFile) {                     \
    fprintf(((Environment *)_environment)->additionalInfoFile, s, a, b);       \
    fprintf(((Environment *)_environment)->additionalInfoFile, "\n");          \
  }

/**
 * @brief Macro to output a line with three parameters on informational file.
 */
#define adiline3(s, a, b, c)                                                   \
  if (((Environment *)_environment)->additionalInfoFile) {                     \
    fprintf(((Environment *)_environment)->additionalInfoFile, s, a, b, c);    \
    fprintf(((Environment *)_environment)->additionalInfoFile, "\n");          \
  }

/**
 * @brief Macro to output a line with four parameters on informational file.
 */
#define adiline4(s, a, b, c, d)                                                \
  if (((Environment *)_environment)->additionalInfoFile) {                     \
    fprintf(((Environment *)_environment)->additionalInfoFile, s, a, b, c, d); \
    fprintf(((Environment *)_environment)->additionalInfoFile, "\n");          \
  }

/**
 * @brief Macro to output a line with five parameters on informational file.
 */
#define adiline5(s, a, b, c, d, e)                                             \
  if (((Environment *)_environment)->additionalInfoFile) {                     \
    fprintf(((Environment *)_environment)->additionalInfoFile, s, a, b, c, d,  \
            e);                                                                \
    fprintf(((Environment *)_environment)->additionalInfoFile, "\n");          \
  }

/**
 * @brief Macro to output a line with six parameters on informational file.
 */
#define adiline6(s, a, b, c, d, e, f)                                          \
  if (((Environment *)_environment)->additionalInfoFile) {                     \
    fprintf(((Environment *)_environment)->additionalInfoFile, s, a, b, c, d,  \
            e, f);                                                             \
    fprintf(((Environment *)_environment)->additionalInfoFile, "\n");          \
  }

/**
 * @brief Macro to output a palette on informational file.
 */
#define adilinepalette(s, c, p)                                                \
  if (((Environment *)_environment)->additionalInfoFile) {                     \
    fprintf(((Environment *)_environment)->additionalInfoFile, s, c);          \
    fprintf(((Environment *)_environment)->additionalInfoFile, ":");           \
    int i = 0;                                                                 \
    for (i = 0; i < c; ++i) {                                                  \
      fprintf(((Environment *)_environment)->additionalInfoFile,               \
              "%2.2x%2.2x%2.2x%2.2x:%2.2x:%s :%2.2x:%2.2x:%2.2x:", p[i].alpha, \
              p[i].red, p[i].green, p[i].blue, p[i].index,                     \
              (p[i].description) ? p[i].description : "", p[i].hardwareIndex,  \
              p[i].used, p[i].count);                                          \
    }                                                                          \
    fprintf(((Environment *)_environment)->additionalInfoFile, "\n");          \
  }

/**
 * @brief Macro to output a "begin bitmap" on informational file.
 */
#define adilinebeginbitmap(s)                                                  \
  if (((Environment *)_environment)->additionalInfoFile) {                     \
    fprintf(((Environment *)_environment)->additionalInfoFile, "%s:", s);      \
  }

/**
 * @brief Macro to output a pixel on informational file.
 */
#define adilinepixel(p)                                                        \
  if (((Environment *)_environment)->additionalInfoFile) {                     \
    fprintf(((Environment *)_environment)->additionalInfoFile, "%2.2x:", p);   \
  }

/**
 * @brief Macro to output an "end bitmap" and new line on informational file.
 */
#define adilineendbitmap()                                                     \
  if (((Environment *)_environment)->additionalInfoFile) {                     \
    fprintf(((Environment *)_environment)->additionalInfoFile, "\n");          \
  }

/**
 * @brief Macro to output an heading line with zero parameters.
 */
#define outhead0(s) outline0n(0, s, 1)

/**
 * @brief Macro to output an heading line with one parameter.
 */
#define outhead1(s, a) outline1n(0, s, a, 1)

/**
 * @brief Macro to output an heading line with two parameters.
 */
#define outhead2(s, a, b) outline2n(0, s, a, b, 1)

/**
 * @brief Macro to output an heading line with three parameters.
 */
#define outhead3(s, a, b, c) outline3n(0, s, a, b, c, 1)

/**
 * @brief Macro to output an heading line with four parameters.
 */
#define outhead4(s, a, b, c, d) outline4n(0, s, a, b, c, d, 1)

/**
 * @brief Macro to output an heading line with five parameters.
 */
#define outhead5(s, a, b, c, d, e) outline5n(0, s, a, b, c, d, e, 1)

/**
 * @brief Macro to output a source line with zero parameters.
 */
#define outline0(s) outline0n(1, s, 1)

/**
 * @brief Macro to output a source line with one parameter.
 */
#define outline1(s, a) outline1n(1, s, a, 1)

/**
 * @brief Macro to output a source line with two parameters.
 */
#define outline2(s, a, b) outline2n(1, s, a, b, 1)

/**
 * @brief Macro to output a source line with three parameters.
 */
#define outline3(s, a, b, c) outline3n(1, s, a, b, c, 1)

/**
 * @brief Macro to output a source line with four parameters.
 */
#define outline4(s, a, b, c, d) outline4n(1, s, a, b, c, d, 1)

/**
 * @brief Macro to output a source line with five parameters.
 */
#define outline5(s, a, b, c, d, e) outline5n(1, s, a, b, c, d, e, 1)

/**
 * @brief Macro to output a source line with six parameters.
 */
#define outline6(s, a, b, c, d, e, f) outline6n(1, s, a, b, c, d, e, f, 1)

/**
 * @brief Macro to output a non ending line with no parameters.
 */
#define out0(s) outline0n(0, s, 0)

/**
 * @brief Macro to output a non ending line with one parameter.
 */
#define out1(s, a) outline1n(0, s, a, 0)

/**
 * @brief Macro to output a non ending line with two parameters.
 */
#define out2(s, a, b) outline2n(0, s, a, b, 0)

/**
 * @brief Macro to output a non ending line with three parameters.
 */
#define out3(s, a, b, c) outline3n(0, s, a, b, c, 0)

/**
 * @brief Macro to output a non ending line with four parameters.
 */
#define out4(s, a, b, c, d) outline4n(0, s, a, b, c, d, 0)

/**
 * @brief Macro to output a non ending line with five parameters.
 */
#define out5(s, a, b, c, d, e) outline5n(0, s, a, b, c, d, e, 0)

/**
 * @brief Macro to output a non ending line with six parameters.
 */
#define out6(s, a, b, c, d, e, f) outline6n(0, s, a, b, c, d, e, f, 0)

/**
 * @brief Macro to output a heading line on linker's configuration with no
 * parameters.
 */
#define cfghead0(s) cfgline0n(0, s, 1)

/**
 * @brief Macro to output a heading line on linker's configuration with one
 * parameter.
 */
#define cfghead1(s, a) cfgline1n(0, s, a, 1)

/**
 * @brief Macro to output a heading line on linker's configuration with two
 * parameters.
 */
#define cfghead2(s, a, b) cfgline2n(0, s, a, b, 1)

/**
 * @brief Macro to output a heading line on linker's configuration with three
 * parameters.
 */
#define cfghead3(s, a, b, c) cfgline3n(0, s, a, b, c, 1)

/**
 * @brief Macro to output a heading line on linker's configuration with four
 * parameters.
 */
#define cfghead4(s, a, b, c, d) cfgline4n(0, s, a, b, c, d, 1)

/**
 * @brief Macro to output a heading line on linker's configuration with five
 * parameters.
 */
#define cfghead5(s, a, b, c, d, e) cfgline5n(0, s, a, b, c, d, e, 1)

/**
 * @brief Macro to output a line on linker's configuration with zero parameters.
 */
#define cfgline0(s) cfgline0n(1, s, 1)

/**
 * @brief Macro to output a line on linker's configuration with one parameter.
 */
#define cfgline1(s, a) cfgline1n(1, s, a, 1)

/**
 * @brief Macro to output a line on linker's configuration with two parameters.
 */
#define cfgline2(s, a, b) cfgline2n(1, s, a, b, 1)

/**
 * @brief Macro to output a line on linker's configuration with three
 * parameters.
 */
#define cfgline3(s, a, b, c) cfgline3n(1, s, a, b, c, 1)

/**
 * @brief Macro to output a line on linker's configuration with four parameters.
 */
#define cfgline4(s, a, b, c, d) cfgline4n(1, s, a, b, c, d, 1)

/**
 * @brief Macro to output a line on linker's configuration with five parameters.
 */
#define cfgline5(s, a, b, c, d, e) cfgline5n(1, s, a, b, c, d, e 1)

/**
 * @brief Macro to output a non ending line on linker's configuration with zero
 * parameters.
 */
#define cfg0(s) cfgline0n(0, s, 0)

/**
 * @brief Macro to output a non ending line on linker's configuration with one
 * parameter.
 */
#define cfg1(s, a) cfgline1n(0, s, a, 0)

/**
 * @brief Macro to output a non ending line on linker's configuration with two
 * parameters.
 */
#define cfg2(s, a, b) cfgline2n(0, s, a, b, 0)

/**
 * @brief Macro to output a non ending line on linker's configuration with three
 * parameters.
 */
#define cfg3(s, a, b, c) cfgline3n(0, s, a, b, c, 0)

/**
 * @brief Macro to output a non ending line on linker's configuration with four
 * parameters.
 */
#define cfg4(s, a, b, c, d) cfgline4n(0, s, a, b, c, d, 0)

/**
 * @brief Macro to output a non ending line on linker's configuration with five
 * parameters.
 */
#define cfg5(s, a, b, c, d, e) cfgline5n(0, s, a, b, c, d, e, 0)

#ifndef _DEBUG

#define deploy(s, e)                                                           \
  if (!_environment->deployed.s) {                                             \
    int ignoreEmptyProcedure = _environment->emptyProcedure;                   \
    _environment->emptyProcedure = 0;                                          \
    cpu_jump(_environment, #s "_after");                                       \
    outembedded0(e);                                                           \
    cpu_label(_environment, #s "_after");                                      \
    _environment->emptyProcedure = ignoreEmptyProcedure;                       \
    _environment->deployed.s = 1;                                              \
  }

#define deploy_preferred(s, e) _environment->deployed.s = 1;

#define deploy_deferred(s, e)                                                  \
  if (!_environment->deployed.s) {                                             \
    outembeddeddef0(e);                                                        \
    _environment->deployed.s = 1;                                              \
  }

#define deploy_inplace(s, e)                                                   \
  if (!_environment->deployed.s) {                                             \
    outembedded0(e);                                                           \
  }

#define deploy_inplace_preferred(s, e)                                         \
  if (_environment->deployed.s) {                                              \
    _environment->deployed.s = 0;                                              \
    deploy_inplace(s, e);                                                      \
    _environment->deployed.s = 1;                                              \
  }

#define deploy_with_vars(s, e, v)                                              \
  if (!_environment->deployed.s) {                                             \
    int ignoreEmptyProcedure = _environment->emptyProcedure;                   \
    _environment->emptyProcedure = 0;                                          \
    cpu_jump(_environment, #s "_after");                                       \
    outembedded0(e);                                                           \
    v(_environment);                                                           \
    cpu_label(_environment, #s "_after");                                      \
    _environment->emptyProcedure = ignoreEmptyProcedure;                       \
    _environment->deployed.s = 1;                                              \
  }

#define deploy_deferred_with_vars(s, e, v)                                     \
  if (!_environment->deployed.s) {                                             \
    outembeddeddef0(e);                                                        \
    v(_environment);                                                           \
    _environment->deployed.s = 1;                                              \
  }

#define deploy_embedded(s, e)                                                  \
  if (!_environment->deployed.embedded.s) {                                    \
    int ignoreEmptyProcedure = _environment->emptyProcedure;                   \
    _environment->emptyProcedure = 0;                                          \
    cpu_jump(_environment, #s "_after");                                       \
    outembedded0(e);                                                           \
    cpu_label(_environment, #s "_after");                                      \
    _environment->emptyProcedure = ignoreEmptyProcedure;                       \
    _environment->deployed.embedded.s = 1;                                     \
  }

#define deploy_deferred_embedded(s, e)                                         \
  if (!_environment->deployed.embedded.s) {                                    \
    outembeddeddef0(e);                                                        \
    _environment->deployed.embedded.s = 1;                                     \
  }

#define deploy_begin(s)                                                        \
  if (!_environment->deployed.s) {                                             \
    int ignoreProtothread = _environment->protothread;                         \
    int ignoreEmptyProcedure = _environment->emptyProcedure;                   \
    _environment->protothread = 0;                                             \
    _environment->emptyProcedure = 0;                                          \
    cpu_jump(_environment, #s "_after");                                       \
    cpu_label(_environment, "lib_" #s);

#define deploy_end(s)                                                          \
  cpu_label(_environment, #s "_after");                                        \
  _environment->protothread = ignoreProtothread;                               \
  _environment->emptyProcedure = ignoreEmptyProcedure;                         \
  _environment->deployed.s = 1;                                                \
  }

#define inline(s)                                                              \
  _environment->embeddedStats.s++;                                             \
  if (!_environment->embedded.s) {

#define no_inline(s)                                                           \
  if (!_environment->embedded.s) {                                             \
    CRITICAL_UNABLE_TO_INLINE(#s);

#define no_embedded(s)                                                         \
  }                                                                            \
  else {                                                                       \
    CRITICAL_UNABLE_TO_EMBED(#s);                                              \
  }

#define embedded(s, e)                                                         \
  }                                                                            \
  else {                                                                       \
    deploy_embedded(s, e)

#define done() }

#define parse_embedded(p, s)                                                   \
  if (strcmp(p, #s) == 0) {                                                    \
    _environment->embedded.s = 1;                                              \
  }

#else

/**
 * @brief Macro to deploy an embedded module.
 */
#define deploy(s, e)                                                           \
  printf("deploy(%s) %s:%d\n", #s, __FILE__, __LINE__);                        \
  if (!_environment->deployed.s) {                                             \
    int ignoreEmptyProcedure = _environment->emptyProcedure;                   \
    _environment->emptyProcedure = 0;                                          \
    cpu_jump(_environment, #s "_after");                                       \
    outembedded0(e);                                                           \
    cpu_label(_environment, #s "_after");                                      \
    _environment->emptyProcedure = ignoreEmptyProcedure;                       \
    _environment->deployed.s = 1;                                              \
    printf(" deployed.%s = 1\n", #s);                                          \
  }

/**
 * @brief Macro to sign as "preferred" the deploy of an embedded module.
 */
#define deploy_preferred(s, e)                                                 \
  printf("deploy_preferred(%s) %s:%d\n", #s, __FILE__, __LINE__);              \
  _environment->deployed.s = 1;                                                \
  printf(" deployed.%s = 1\n", #s);

/**
 * @brief Macro to sign as "deferred" the deploy of an embedded module.
 */
#define deploy_deferred(s, e)                                                  \
  printf("deploy_deferred(%s) %s:%d\n", #s, __FILE__, __LINE__);               \
  if (!_environment->deployed.s) {                                             \
    outembeddeddef0(e);                                                        \
    _environment->deployed.s = 1;                                              \
    printf(" deployed.%s = 1\n", #s);                                          \
  }

/**
 * @brief Macro to "in place" deploy of an embedded module.
 */
#define deploy_inplace(s, e)                                                   \
  printf("deploy_inplace(%s) %s:%d\n", #s, __FILE__, __LINE__);                \
  if (!_environment->deployed.s) {                                             \
    outembedded0(e);                                                           \
  }

/**
 * @brief Macro to "in place" deploy of an "preferred" embedded module.
 */
#define deploy_inplace_preferred(s, e)                                         \
  printf("deploy_inplace_preferred(%s) %s:%d\n", #s, __FILE__, __LINE__);      \
  if (_environment->deployed.s) {                                              \
    _environment->deployed.s = 0;                                              \
    deploy_inplace(s, e);                                                      \
    _environment->deployed.s = 1;                                              \
    printf(" deployed.%s = 1\n", #s);                                          \
  }

/**
 * @brief Macro to deploy of an embedded module with initialization.
 */
#define deploy_with_vars(s, e, v)                                              \
  printf("deploy_with_vars(%s) %s:%d\n", #s, __FILE__, __LINE__);              \
  if (!_environment->deployed.s) {                                             \
    int ignoreEmptyProcedure = _environment->emptyProcedure;                   \
    _environment->emptyProcedure = 0;                                          \
    cpu_jump(_environment, #s "_after");                                       \
    outembedded0(e);                                                           \
    v(_environment);                                                           \
    cpu_label(_environment, #s "_after");                                      \
    _environment->emptyProcedure = ignoreEmptyProcedure;                       \
    _environment->deployed.s = 1;                                              \
    printf(" deployed.%s = 1\n", #s);                                          \
  }

/**
 * @brief Macro to mark as "deferred" a deploy of an embedded module with
 * initialization.
 */
#define deploy_deferred_with_vars(s, e, v)                                     \
  printf("deploy_deferred_with_vars(%s) %s:%d\n", #s, __FILE__, __LINE__);     \
  if (!_environment->deployed.s) {                                             \
    outembeddeddef0(e);                                                        \
    v(_environment);                                                           \
    _environment->deployed.s = 1;                                              \
    printf(" deployed.%s = 1\n", #s);                                          \
  }

/**
 * @brief Macro to deploy of an embedded module.
 */
#define deploy_embedded(s, e)                                                  \
  printf("deploy_embedded(%s) %s:%d\n", #s, __FILE__, __LINE__);               \
  if (!_environment->deployed.embedded.s) {                                    \
    int ignoreEmptyProcedure = _environment->emptyProcedure;                   \
    _environment->emptyProcedure = 0;                                          \
    cpu_jump(_environment, #s "_after");                                       \
    outembedded0(e);                                                           \
    cpu_label(_environment, #s "_after");                                      \
    _environment->emptyProcedure = ignoreEmptyProcedure;                       \
    _environment->deployed.embedded.s = 1;                                     \
    printf(" deployed.%s = 1\n", #s);                                          \
  }

/**
 * @brief Macro to "deferred" deploy of an embedded module.
 */
#define deploy_deferred_embedded(s, e)                                         \
  printf("deploy_deferred_embedded(%s) %s:%d\n", #s, __FILE__, __LINE__);      \
  if (!_environment->deployed.embedded.s) {                                    \
    outembeddeddef0(e);                                                        \
    _environment->deployed.embedded.s = 1;                                     \
    printf(" deployed.%s = 1\n", #s);                                          \
  }

/**
 * @brief Macro to mark the beginning of the deploy.
 */
#define deploy_begin(s)                                                        \
  printf("deploy_begin(%s) %s:%d\n", #s, __FILE__, __LINE__);                  \
  if (!_environment->deployed.s) {                                             \
    int ignoreProtothread = _environment->protothread;                         \
    int ignoreEmptyProcedure = _environment->emptyProcedure;                   \
    _environment->protothread = 0;                                             \
    _environment->emptyProcedure = 0;                                          \
    cpu_jump(_environment, #s "_after");                                       \
    cpu_label(_environment, "lib_" #s);

/**
 * @brief Macro to mark the ending of the deploy.
 */
#define deploy_end(s)                                                          \
  printf("deploy_end(%s) %s:%d\n", #s, __FILE__, __LINE__);                    \
  cpu_label(_environment, #s "_after");                                        \
  _environment->protothread = ignoreProtothread;                               \
  _environment->emptyProcedure = ignoreEmptyProcedure;                         \
  _environment->deployed.s = 1;                                                \
  printf(" deployed.%s = 1\n", #s);                                            \
  }

/**
 * @brief Macro to mark the beginning of inlining section if no embedded
 * module is deployed.
 */
#define inline(s)                                                              \
  _environment->embeddedStats.s++;                                             \
  if (!_environment->embedded.s) {

/**
 * @brief Macro to mark the absence of inlining section if no embedded
 * module is deployed.
 */
#define no_inline(s)                                                           \
  if (!_environment->embedded.s) {                                             \
    CRITICAL_UNABLE_TO_INLINE(#s);

/**
 * @brief Macro to mark the beginning of embedded section if no embedded
 * module is present.
 */
#define no_embedded(s)                                                         \
  }                                                                            \
  else {                                                                       \
    CRITICAL_UNABLE_TO_EMBED(#s);                                              \
  }

/**
 * @brief Macro to mark the beginning of embedded section if no inline
 * section is included.
 */
#define embedded(s, e)                                                         \
  }                                                                            \
  else {                                                                       \
    deploy_embedded(s, e)

/**
 * @brief Macro to mark the ending of embedding.
 */
#define done() }

/**
 * @brief Macro to parse the embedded module.
 */
#define parse_embedded(p, s)                                                   \
  if (strcmp(p, #s) == 0) {                                                    \
    _environment->embedded.s = 1;                                              \
  }

#endif

/**
 * @brief Macro to print the stats about the embedded modules.
 */
#define stats_embedded(s)                                                      \
  printf("%s:\t%d\t%s\t\n", #s, _environment->embeddedStats.s,                 \
         _environment->embedded.s ? "embedded" : "inline");

/**
 * Macro used to check if (exclusive) output file type is compatible-
 */
#define BUILD_CHECK_FILETYPE(_environment, _filetype)                          \
  if (_environment->outputFileType != _filetype) {                             \
    CRITICAL_UNSUPPORTED_OUTPUT_FILE_TYPE(                                     \
        OUTPUT_FILE_TYPE_AS_STRING[_filetype]);                                \
  }

/**
 * Macro used to remove a file safely.
 */
#define BUILD_SAFE_REMOVE(_environment, filename)                              \
  system_remove_safe(_environment, filename);

/**
 * Macro used to move a file safely.
 */
#define BUILD_SAFE_MOVE(_environment, source, destination)                     \
  system_move_safe(_environment, source, destination)

/**
 * Macro used to retrieve the correct filename for the CC65 assembler.
 */
#define BUILD_TOOLCHAIN_CC65_GET_EXECUTABLE(_environment, executableName)      \
  if (_environment->compilerFileName) {                                        \
    sprintf(executableName, "%s", _environment->compilerFileName);             \
  } else if (access("cc65\\bin\\cl65.exe", F_OK) == 0) {                       \
    sprintf(executableName, "%s", "cc65\\bin\\cl65.exe");                      \
  } else if (access("modules\\cc65\\bin\\cl65.exe", F_OK) == 0) {              \
    sprintf(executableName, "%s", "cc65\\bin\\cl65.exe");                      \
  } else if (access("..\\modules\\cc65\\bin\\cl65.exe", F_OK) == 0) {          \
    sprintf(executableName, "%s", "..\\modules\\cc65\\bin\\cl65.exe");         \
  } else if (access("cc65/bin/cl65", F_OK) == 0) {                             \
    sprintf(executableName, "%s", "cc65/bin/cl65");                            \
  } else if (access("modules//cc65/bin/cl65", F_OK) == 0) {                    \
    sprintf(executableName, "%s", "modules/cc65/bin/cl65");                    \
  } else if (access("../modules//cc65/bin/cl65", F_OK) == 0) {                 \
    sprintf(executableName, "%s", "../modules/cc65/bin/cl65");                 \
  } else {                                                                     \
    sprintf(executableName, "%s", "cl65");                                     \
  }

/**
 * Macro used to retrieve the option to generate a listing of assembled file.
 */
#define BUILD_TOOLCHAIN_CC65_GET_LISTING_FILE(_environment, listingFileName)   \
  memset(listingFileName, 0, MAX_TEMPORARY_STORAGE);                           \
  if (_environment->listingFileName) {                                         \
    sprintf(listingFileName, "-l \"%s\"", _environment->listingFileName);      \
  } else {                                                                     \
    strcopy(listingFileName, "");                                              \
  }

/**
 * Macro used to assemble the generated assembly using CC65 assembler.
 */
#define BUILD_TOOLCHAIN_CC65_EXEC(_environment, target, executableName,        \
                                  listingFileName, additionalParameters)       \
  sprintf(commandLine, "\"%s\" %s -o \"%s\" %s -t %s -C \"%s\" \"%s\"",        \
          executableName, listingFileName, _environment->exeFileName,          \
          additionalParameters, target, _environment->configurationFileName,   \
          _environment->asmFileName);                                          \
  if (system_call(_environment, commandLine)) {                                \
    printf("The compilation of assembly program failed.\n\n");                 \
    printf("Please check if %s is correctly installed.\n\n", executableName);  \
    printf("For more info, please visit: "                                     \
           "https://ugbasic.iwashere.eu/install.\n\n");                        \
  };

/**
 * Macro used to retrieve the correct filename for the Z80ASM assembler.
 */
#define BUILD_TOOLCHAIN_Z88DK_GET_EXECUTABLE_Z80ASM(_environment,              \
                                                    executableName)            \
  if (_environment->compilerFileName) {                                        \
    sprintf(executableName, "%s", _environment->compilerFileName);             \
  } else if (access("modules\\z88dk\\src\\z80asm\\z88dk-z80asm.exe", F_OK) ==  \
             0) {                                                              \
    sprintf(executableName, "%s",                                              \
            "..\\modules\\z88dk\\src\\z80asm\\z88dk-z80asm.exe");              \
  } else if (access("..\\modules\\z88dk\\src\\z80asm\\z88dk-z80asm.exe",       \
                    F_OK) == 0) {                                              \
    sprintf(executableName, "%s",                                              \
            "..\\modules\\z88dk\\src\\z80asm\\z88dk-z80asm.exe");              \
  } else if (access("modules/z88dk/src/z80asm/z88dk-z80asm", F_OK) == 0) {     \
    sprintf(executableName, "%s", "modules/z88dk/src/z80asm/z88dk-z80asm");    \
  } else if (access("../modules/z88dk/src/z80asm/z88dk-z80asm", F_OK) == 0) {  \
    sprintf(executableName, "%s", "../modules/z88dk/src/z80asm/z88dk-z80asm"); \
  } else {                                                                     \
    sprintf(executableName, "%s", "z88dk-z80asm");                             \
  }

/**
 * Macro used to retrieve the option to generate a listing of assembled file.
 */
#define BUILD_TOOLCHAIN_Z88DK_GET_LISTING_FILE(_environment, listingFileName)  \
  (void)listingFileName;                                                       \
  if (_environment->listingFileName) {                                         \
    sprintf(listingFileName, "-l -m -s -g"); /* -m -s -g */                    \
  } else {                                                                     \
    strcopy(listingFileName, "-m -s -g");                                      \
  }

/**
 * Macro used to assemble the generated assembly using Z80ASM assembler.
 */
#define BUILD_TOOLCHAIN_Z88DK_EXEC(_environment, target, executableName,       \
                                   listingFileName, cpu)                       \
  sprintf(commandLine, "\"%s\" -m=%s %s -D__%s__ -b \"%s\"", executableName,   \
          cpu, listingFileName, target, _environment->asmFileName);            \
  if (system_call(_environment, commandLine)) {                                \
    printf("The compilation of assembly program failed.\n\n");                 \
    printf("Please check if %s is correctly installed.\n\n", executableName);  \
    printf("For more info, please visit: "                                     \
           "https://ugbasic.iwashere.eu/install.\n\n");                        \
    return;                                                                    \
  };                                                                           \
  if (_environment->listingFileName) {                                         \
    char *p = strdup(_environment->asmFileName);                               \
    char *q = strchr(p, '.');                                                  \
    if (q) {                                                                   \
      strcopy(q, ".lis");                                                      \
    }                                                                          \
    BUILD_SAFE_MOVE(_environment, p, _environment->listingFileName);           \
  }

/**
 * Macro used to retrieve the correct filename for the APPMAKE utility.
 */
#define BUILD_TOOLCHAIN_Z88DK_GET_EXECUTABLE_APPMAKE(_environment,             \
                                                     executableName)           \
  if (_environment->appMakerFileName) {                                        \
    sprintf(executableName, "%s", _environment->appMakerFileName);             \
  } else if (access("modules\\z88dk\\src\\appmake\\z88dk-appmake.exe",         \
                    F_OK) == 0) {                                              \
    sprintf(executableName, "%s",                                              \
            "..\\modules\\z88dk\\src\\appmake\\z88dk-appmake.exe");            \
  } else if (access("..\\modules\\z88dk\\src\\appmake\\z88dk-appmake.exe",     \
                    F_OK) == 0) {                                              \
    sprintf(executableName, "%s",                                              \
            "..\\modules\\z88dk\\src\\appmake\\z88dk-appmake.exe");            \
  } else if (access("modules/z88dk/src/appmake/z88dk-appmake", F_OK) == 0) {   \
    sprintf(executableName, "%s", "modules/z88dk/src/appmake/z88dk-appmake");  \
  } else if (access("../modules/z88dk/src/appmake/z88dk-appmake", F_OK) ==     \
             0) {                                                              \
    sprintf(executableName, "%s",                                              \
            "../modules/z88dk/src/appmake/z88dk-appmake");                     \
  } else {                                                                     \
    sprintf(executableName, "%s", "z88dk-appmake");                            \
  }

/**
 * Macro used to retrieve the correct filename for the ASM6809 assembler.
 */
#define BUILD_TOOLCHAIN_ASM6809_GET_EXECUTABLE(_environment, executableName)   \
  if (_environment->compilerFileName) {                                        \
    sprintf(executableName, "%s", _environment->compilerFileName);             \
  } else if (access("modules\\asm6809\\src\\asm6809.exe", F_OK) == 0) {        \
    sprintf(executableName, "%s", "modules\\asm6809\\src\\asm6809.exe");       \
  } else if (access("..\\modules\\asm6809\\src\\asm6809.exe", F_OK) == 0) {    \
    sprintf(executableName, "%s", "..\\modules\\asm6809\\src\\asm6809.exe");   \
  } else if (access("modules/asm6809/src/asm6809", F_OK) == 0) {               \
    sprintf(executableName, "%s", "modules/asm6809/src/asm6809");              \
  } else if (access("../modules/asm6809/src/asm6809", F_OK) == 0) {            \
    sprintf(executableName, "%s", "../modules/asm6809/src/asm6809");           \
  } else if (access("asm6809\\bin\\asm6809.exe", F_OK) == 0) {                 \
    sprintf(executableName, "%s", "asm6809\\bin\\asm6809.exe");                \
  } else {                                                                     \
    sprintf(executableName, "%s", "asm6809");                                  \
  }

/**
 * Macro used to retrieve the option to generate a listing of assembled file.
 */
#define BUILD_TOOLCHAIN_ASM6809_GET_LISTING_FILE(_environment,                 \
                                                 listingFileName)              \
  memset(listingFileName, 0, MAX_TEMPORARY_STORAGE);                           \
  if (_environment->listingFileName) {                                         \
    sprintf(listingFileName, "-l \"%s\"", _environment->listingFileName);      \
  } else {                                                                     \
    strcopy(listingFileName, "");                                              \
  }

/**
 * Macro used to assemble the generated assembly using ASM6809 assembler.
 */
#define BUILD_TOOLCHAIN_ASM6809EXEC(_environment, flag, startingAddress,       \
                                    executableName, listingFileName)           \
  sprintf(commandLine, "\"%s\" %s -o \"%s\" %s -e %d \"%s\"", executableName,  \
          listingFileName, _environment->exeFileName, flag, startingAddress,   \
          _environment->asmFileName);                                          \
  if (system_call(_environment, commandLine)) {                                \
    printf("The compilation of assembly program failed.\n\n");                 \
    printf("Please check if %s is correctly installed.\n\n", executableName);  \
    printf("For more informations, please visit: "                             \
           "https://ugbasic.iwashere.eu/install.\n\n");                        \
  };

/**
 * Macro used to retrieve the correct filename for the DECB utility.
 */
#define BUILD_TOOLCHAIN_DECB_GET_EXECUTABLE(_environment, executableName)      \
  if (_environment->decbFileName) {                                            \
    sprintf(executableName, "%s", _environment->decbFileName);                 \
  } else if (access("modules\\toolshed\\build\\unix\\decb\\decb.exe", F_OK) == \
             0) {                                                              \
    sprintf(executableName, "%s",                                              \
            "modules\\toolshed\\build\\unix\\decb\\decb.exe");                 \
  } else if (access("modules/toolshed/build/unix/decb/decb", F_OK) == 0) {     \
    sprintf(executableName, "%s", "modules/toolshed/build/unix/decb/decb");    \
  } else if (access("..\\modules\\toolshed\\build\\unix\\decb\\decb.exe",      \
                    F_OK) == 0) {                                              \
    sprintf(executableName, "%s",                                              \
            "..\\modules\\toolshed\\build\\unix\\decb\\decb.exe");             \
  } else if (access("../modules/toolshed/build/unix/decb/decb", F_OK) == 0) {  \
    sprintf(executableName, "%s", "../modules/toolshed/build/unix/decb/decb"); \
  } else {                                                                     \
    sprintf(executableName, "%s", "decb");                                     \
  }

/**
 * Macro used to build up a disk using DECB utility.
 */
#define BUILD_TOOLCHAIN_DECB(_environment, executableName, binaryFileName)     \
  sprintf(commandLine, "\"%s\" dskini \"%s\"", executableName,                 \
          _environment->exeFileName);                                          \
  if (system_call(_environment, commandLine)) {                                \
    printf("The compilation of assembly program failed.\n\n");                 \
    printf("Please check if %s is correctly installed.\n\n", executableName);  \
    printf("For more informations, please visit: "                             \
           "https://ugbasic.iwashere.eu/install.\n\n");                        \
  };                                                                           \
  sprintf(commandLine, "\"%s\" copy -2 \"%s\" \"%s,%s\"", executableName,      \
          binaryFileName, _environment->exeFileName,                           \
          strtoupper(basename(binaryFileName)));                               \
  if (system_call(_environment, commandLine)) {                                \
    printf("The compilation of assembly program failed.\n\n");                 \
    printf("Please check if %s is correctly installed.\n\n", executableName);  \
    printf("For more informations, please visit: "                             \
           "https://ugbasic.iwashere.eu/install.\n\n");                        \
  };

#define BUILD_TOOLCHAIN_DIR2ATR_GET_EXECUTABLE(_environment, executableName)   \
  {                                                                            \
    if (_environment->dir2atrFileName) {                                       \
      sprintf(executableName, "%s", _environment->dir2atrFileName);            \
    } else if (access("..\\modules\\atarisio\\tools\\dir2atr.exe", F_OK) ==    \
               0) {                                                            \
      sprintf(executableName, "%s",                                            \
              "..\\modules\\atarisio\\tools\\dir2atr.exe");                    \
    } else if (access("../modules/atarisio/tools/dir2atr", F_OK) == 0) {       \
      sprintf(executableName, "%s", "../modules/atarisio/tools/dir2atr");      \
    } else if (access("modules\\atarisio\\tools\\dir2atr.exe", F_OK) == 0) {   \
      sprintf(executableName, "%s", "modules\\atarisio\\tools\\dir2atr.exe");  \
    } else if (access("modules/atarisio/tools/dir2atr", F_OK) == 0) {          \
      sprintf(executableName, "%s", "modules/atarisio/tools/dir2atr");         \
    } else {                                                                   \
      sprintf(executableName, "%s", "dir2atr");                                \
    }                                                                          \
  }

/**
 * Macro used to retrieve the correct filename for the DSKTOOLS utility.
 */
#define BUILD_TOOLCHAIN_DSKTOOLS_GET_EXECUTABLE(_environment, executableName)  \
  {                                                                            \
    if (_environment->dsktoolsFileName) {                                      \
      sprintf(executableName, "%s", _environment->dsktoolsFileName);           \
    } else if (access("..\\modules\\dsktools\\bin\\cptodsk.exe", F_OK) == 0) { \
      sprintf(executableName, "%s",                                            \
              "..\\ugbasic\\modules\\dsktools\\bin\\cptodsk.exe");             \
    } else if (access("../modules/dsktools/bin/cptodsk", F_OK) == 0) {         \
      sprintf(executableName, "%s", "../modules/dsktools/bin/cptodsk");        \
    } else if (access("modules\\dsktools\\bin\\cptodsk.exe", F_OK) == 0) {     \
      sprintf(executableName, "%s", "modules\\dsktools\\bin\\cptodsk.exe");    \
    } else if (access("modules/dsktools/bin/cptodsk", F_OK) == 0) {            \
      sprintf(executableName, "%s", "modules/dsktools/bin/cptodsk");           \
    } else {                                                                   \
      sprintf(executableName, "%s", "cptodsk");                                \
    }                                                                          \
  }

/**
 * Macro used to retrieve the correct filename for the DIR2ATR utility.
 */
#define BUILD_TOOLCHAIN_DIR2ATR(_environment, executableName, bootCodePath,    \
                                contentPath, atrFileName, pipes)               \
  {                                                                            \
    int pathSeparatorChanged = 0;                                              \
    if (contentPath[strlen(contentPath) - 1] == PATH_SEPARATOR) {              \
      contentPath[strlen(contentPath) - 1] = 0;                                \
      pathSeparatorChanged = 1;                                                \
    }                                                                          \
    sprintf(commandLine, "\"%s\" -S -p -B \"%s\" \"%s\" \"%s\" %s",            \
            executableName, bootCodePath, atrFileName, contentPath, pipes);    \
    if (system_call(_environment, commandLine)) {                              \
      printf("The compilation of assembly program failed.\n\n");               \
      printf("Please check if %s is correctly installed.\n\n",                 \
             executableName);                                                  \
      printf("For more informations, please visit: "                           \
             "https://ugbasic.iwashere.eu/install.\n\n");                      \
    };                                                                         \
    if (pathSeparatorChanged) {                                                \
      contentPath[strlen(contentPath)] = PATH_SEPARATOR;                       \
    }                                                                          \
  }

/**
 * Macro used to retrieve the correct filename for the AS61860 assembler.
 */
#define BUILD_TOOLCHAIN_ASXV5PXX_GET_EXECUTABLE_AS61860(_environment,          \
                                                        executableName)        \
  if (_environment->compilerFileName) {                                        \
    sprintf(executableName, "%s", _environment->compilerFileName);             \
  } else if (access("modules\\asxv5pxx\\asxmak\\linux\\exe\\as61860.exe",      \
                    F_OK) == 0) {                                              \
    sprintf(executableName, "%s",                                              \
            "modules\\asxv5pxx\\asxmak\\linux\\exe\\as61860.exe");             \
  } else if (access("..\\modules\\asxv5pxx\\asxmak\\linux\\exe\\as61860.exe",  \
                    F_OK) == 0) {                                              \
    sprintf(executableName, "%s",                                              \
            "..\\modules\\asxv5pxx\\asxmak\\linux\\exe\\as61860.exe");         \
  } else if (access("modules/asxv5pxx/asxmak/linux/exe/as61860", F_OK) == 0) { \
    sprintf(executableName, "%s",                                              \
            "modules/asxv5pxx/asxmak/linux/exe/as61860");                      \
  } else if (access("../modules/asxv5pxx/asxmak/linux/exe/as61860", F_OK) ==   \
             0) {                                                              \
    sprintf(executableName, "%s",                                              \
            "../modules/asxv5pxx/asxmak/linux/exe/as61860");                   \
  } else {                                                                     \
    sprintf(executableName, "%s", "as61860");                                  \
  }

/**
 * Macro used to assemble the generated assembly for the AS61860 assembler.
 */
#define BUILD_TOOLCHAIN_ASXV5PXX_EXEC(_environment, target, executableName)    \
  sprintf(commandLine, "\"%s\" -gloaxsff \"%s\"", executableName,              \
          _environment->asmFileName);                                          \
  if (system_call(_environment, commandLine)) {                                \
    printf("The compilation of assembly program failed.\n\n");                 \
    printf("Please check if %s is correctly installed.\n\n", executableName);  \
    printf("For more info, please visit: "                                     \
           "https://ugbasic.iwashere.eu/install.\n\n");                        \
    return;                                                                    \
  };                                                                           \
  if (_environment->listingFileName) {                                         \
    char *p = strdup(_environment->asmFileName);                               \
    char *q = strchr(p, '.');                                                  \
    if (q) {                                                                   \
      strcopy(q, ".lst");                                                      \
    }                                                                          \
    BUILD_SAFE_MOVE(_environment, p, _environment->listingFileName);           \
  }

/**
 * Macro used to retrieve the correct filename for the ASLINK utility.
 */
#define BUILD_TOOLCHAIN_ASXV5PXX_GET_EXECUTABLE_ASLINK(_environment,           \
                                                       executableName)         \
  if (_environment->asLinkerFileName) {                                        \
    sprintf(executableName, "%s", _environment->asLinkerFileName);             \
  } else if (access("modules\\asxv5pxx\\asxmak\\linux\\exe\\aslink.exe",       \
                    F_OK) == 0) {                                              \
    sprintf(executableName, "%s",                                              \
            "modules\\asxv5pxx\\asxmak\\linux\\exe\\aslink.exe");              \
  } else if (access("..\\modules\\asxv5pxx\\asxmak\\linux\\exe\\aslink.exe",   \
                    F_OK) == 0) {                                              \
    sprintf(executableName, "%s",                                              \
            "..\\modules\\asxv5pxx\\asxmak\\linux\\exe\\aslink.exe");          \
  } else if (access("modules/asxv5pxx/asxmak/linux/exe/aslink", F_OK) == 0) {  \
    sprintf(executableName, "%s", "modules/asxv5pxx/asxmak/linux/exe/aslink"); \
  } else if (access("../modules/asxv5pxx/asxmak/linux/exe/aslink", F_OK) ==    \
             0) {                                                              \
    sprintf(executableName, "%s",                                              \
            "../modules/asxv5pxx/asxmak/linux/exe/aslink");                    \
  } else {                                                                     \
    sprintf(executableName, "%s", "aslink");                                   \
  }

/**
 * Macro used to retrieve the correct filename for the NASM assembler.
 */
#define BUILD_TOOLCHAIN_NASM_GET_EXECUTABLE(_environment, executableName)      \
  if (_environment->compilerFileName) {                                        \
    sprintf(executableName, "%s", _environment->compilerFileName);             \
  } else if (access("modules\\nasm\\nasm.exe", F_OK) == 0) {                   \
    sprintf(executableName, "%s", "modules\\nasm\\nasm.exe");                  \
  } else if (access("..\\modules\\nasm\\nasm.exe", F_OK) == 0) {               \
    sprintf(executableName, "%s", "..\\modules\\nasm\\nasm.exe");              \
  } else if (access("modules/nasm/nasm", F_OK) == 0) {                         \
    sprintf(executableName, "%s", "modules/nasm/nasm");                        \
  } else if (access("../modules/nasm/nasm", F_OK) == 0) {                      \
    sprintf(executableName, "%s", "../modules/nasm/nasm");                     \
  } else {                                                                     \
    sprintf(executableName, "%s", "nasm");                                     \
  }

/**
 * Macro used to retrieve the correct filename for the generated list file for
 * NASM.
 */
#define BUILD_TOOLCHAIN_NASM_GET_LISTING_FILE(_environment, listingFileName)   \
  memset(listingFileName, 0, MAX_TEMPORARY_STORAGE);                           \
  if (_environment->listingFileName) {                                         \
    sprintf(listingFileName, "-l \"%s\"", _environment->listingFileName);      \
  } else {                                                                     \
    strcopy(listingFileName, "");                                              \
  }

/**
 * Macro used to assemble the generated assembly for the NASM assembler.
 */
#define BUILD_TOOLCHAIN_NASM_EXEC(_environment, target, executableName,        \
                                  listingFileName, cpu)                        \
  sprintf(commandLine, "\"%s\" -f bin \"%s\" -o \"%s\" %s", executableName,    \
          _environment->asmFileName, _environment->exeFileName,                \
          listingFileName);                                                    \
  if (system_call(_environment, commandLine)) {                                \
    printf("The compilation of assembly program failed.\n\n");                 \
    printf("Please check if %s is correctly installed.\n\n", executableName);  \
    printf("For more info, please visit: "                                     \
           "https://ugbasic.iwashere.eu/install.\n\n");                        \
    return;                                                                    \
  };                                                                           \
  if (_environment->listingFileName) {                                         \
    char *p = strdup(_environment->asmFileName);                               \
    char *q = strchr(p, '.');                                                  \
    if (q) {                                                                   \
      strcopy(q, ".lis");                                                      \
    }                                                                          \
    BUILD_SAFE_MOVE(_environment, p, _environment->listingFileName);           \
  }

/**
 * @brief Macro used as place holder for functions.
 */
#define FUNCTION_STUB(t)                                                       \
  Variable *result = variable_temporary(_environment, t, "(stub)");            \
  return result;

/**
 * @brief Initialize a temporary peephole buffer (linked to current source
 * position)
 */
#define PO_BUF_TMP po_buf_tmp(__FILE__, __LINE__)

/**
 * @brief Destroy peephole buffer (linked to current source position)
 */
#define PO_BUF_DESTROY po_buf_tmp_destroy(__FILE__)

#endif
