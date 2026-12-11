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
#include <stdarg.h>

static void buffered_realloc(Environment *_environment, const char *_ptr,
                             int _size) {
  if (_environment->bufferOutput[_environment->currentBufferOutput]) {
    _environment->bufferOutput[_environment->currentBufferOutput] = realloc(
        _environment->bufferOutput[_environment->currentBufferOutput],
        _environment->bufferOutputSize[_environment->currentBufferOutput] +
            _size);
  } else {
    _environment->bufferOutput[_environment->currentBufferOutput] =
        malloc(_size);
  }
  memcpy(_environment->bufferOutput[_environment->currentBufferOutput] +
             _environment->bufferOutputSize[_environment->currentBufferOutput],
         _ptr, _size);
  _environment->bufferOutputSize[_environment->currentBufferOutput] += _size;
}

/**
 * @brief Print a formatted string on output buffer (deferred write)
 *
 * This function formats a string with variable arguments according to `_format`
 * and writes it to an in-memory buffer managed via `_environment`,
 * transparently expanding the buffer whenever the available space is
 * insufficient.
 *
 * @param _environment Pointer to the environment/context that manages the write
 * buffer, its allocated capacity, and the current position.
 * @param _stream Formal parameter retained for analogy or compatibility with
 * `fprintf` but currently ignored and used solely for interface consistency.
 * @param _format A `printf`-style format string that specifies how the variable
 * arguments should be formatted.
 * @param ... A variable list of arguments corresponding to the format
 * specifiers present in `_format`.
 */
void buffered_fprintf(Environment *_environment, FILE *_stream,
                      const char *_format, ...) {
  char temporaryBuffer[MAX_TEMPORARY_STORAGE * 16];
  va_list args;
  va_start(args, _format);
  // vfprintf( _stream, _format, args );
  vsprintf(temporaryBuffer, _format, args);
  buffered_realloc(_environment, temporaryBuffer, strlen(temporaryBuffer));
  va_end(args);
}

/**
 * @brief Put a string on output buffer (deferred write)
 *
 * This function replicates the behavior of the standard `fputs` function, but
 * redirects the output to an in-memory buffer managed via an `_environment`
 * structure, which automatically resizes dynamically if there is insufficient
 * space.
 *
 * @param _environment A pointer to the application context/environment that
 * holds and manages the write buffer, its capacity, and the current write
 * position.
 * @param _string A C-style string (null-terminated by `\0`) to be appended to
 * the buffer.
 * @param _stream Formal parameter retained for signature compatibility with
 * `fputs`, but not used within the implementation.
 * @return 0 always.
 */
int buffered_fputs(Environment *_environment, const char *_string,
                   FILE *_stream) {
  if (!_string)
    return 0;

  buffered_realloc(_environment, _string, strlen(_string));
  return 0;
}

/**
 * @brief Write a "buffer" on output buffer (deferred write)
 *
 * This function replicates the behavior of the standard `fwrite` function, but
 * redirects the output to an in-memory buffer managed via an `_environment`
 * structure, which automatically resizes dynamically if there is insufficient
 * space.
 *
 * @param _environment A pointer to the application context/environment that
 * holds and manages the write buffer, its capacity, and the current write
 * position.
 * @param _data Pointer to buffer to write.
 * @param _size Size of the buffer to write.
 * @param _count Number of buffer to write.
 * @param _stream Formal parameter retained for signature compatibility with
 * `fwrite`, but not used within the implementation.
 * @return total bytes written on output buffer.
 */
size_t buffered_fwrite(Environment *_environment, void *_data, size_t _size,
                       size_t _count, FILE *_stream) {
  if (!_data)
    return 0;
  if ((_size * _count) == 0)
    return 0;
  buffered_realloc(_environment, _data, _size * _count);
  return _size * _count;
}

/**
 * @brief Push the output buffer on the stack
 *
 * This function saves the current output buffer onto a stack managed within
 * `_environment` and initializes a new, empty buffer, which will then serve as
 * the target for subsequent output operations (such as `buffered_fputs` or
 * `buffered_fprintf`). Useful when it is necessary to isolate or temporarily
 * capture a portion of the output—for instance, to generate a nested block,
 * reorder the output sequence, or inspect/transform a segment before merging or
 * flushing it. Every `buffered_push_output` call must be balanced by a
 * corresponding restoration or extraction operation (e.g., a pop or flush) to
 * prevent an unemptied stack.
 *
 * @param _environment`Pointer to the application context/environment that
 * maintains the active output buffer and the stack of previous buffers.
 */
void buffered_push_output(Environment *_environment) {
  ++_environment->currentBufferOutput;
}

/**
 * @brief Pop the output buffer from the stack
 *
 * This function retrieves the output buffer stored at the top of the stack
 * within `_environment` and restores it as the active output buffer, while fr
 * ee the temporary buffer that was previously active (created via
 * `buffered_push_output`). Every call to `buffered_pop_output` must correspond
 * to a preceding call to `buffered_push_output` within the same execution flow
 * to ensure consistent buffer nesting.
 *
 * @param _environment`Pointer to the application context/environment that
 * maintains the active output buffer and the stack of previous buffers.
 */
void buffered_pop_output(Environment *_environment) {
  _environment->bufferOutput[_environment->currentBufferOutput] = NULL;
  _environment->bufferOutputSize[_environment->currentBufferOutput] = 0;
  --_environment->currentBufferOutput;
}

/**
 * @brief Write the actual output buffer on file
 *
 * This function sends the content currently accumulated in the active output
 * buffer—managed via `_environment`—to the output stream `_stream`.
 *
 * @param _environment Pointer to the application context/environment that holds
 *  the active output buffer and its associated metadata (such as size/length or
 *  current position).
 * @param _stream Pointer to the destination stream to which the buffer content
 *  should be written.
 */
void buffered_output(Environment *_environment, FILE *_stream) {
  if (_stream) {
    fwrite(_environment->bufferOutput[_environment->currentBufferOutput], 1,
           _environment->bufferOutputSize[_environment->currentBufferOutput],
           _stream);
  }
}

/**
 * @brief Prepends the output buffer with the last one on the stack.
 *
 * This function prepends the content of the currently active output buffer to
 * the beginning of the buffer stored at the top of the stack within
 * `_environment`, sets this combined buffer as the new active buffer, and
 * removes ("pops") the original top element from the stack. Unlike a standard
 * `pop` operation—which might discard or overwrite data—this function places
 * the current buffer *in front* of the one retrieved from the stack
 * (`[current_buffer][buffer_from_stack]`). This is useful, for instance, for
 * prepending headers, prologues, or directives that are generated after the
 * subsequent body content has already been produced.
 *
 * @param _environment Pointer to the application context/environment that holds
 * the active output buffer and the stack of saved buffers.
 */
void buffered_prepend_output(Environment *_environment) {
  char *p = malloc(
      _environment->bufferOutputSize[_environment->currentBufferOutput - 1] +
      _environment->bufferOutputSize[_environment->currentBufferOutput]);
  memset(p, 0,
         _environment->bufferOutputSize[_environment->currentBufferOutput - 1] +
             _environment->bufferOutputSize[_environment->currentBufferOutput]);
  memcpy(p, _environment->bufferOutput[_environment->currentBufferOutput],
         _environment->bufferOutputSize[_environment->currentBufferOutput]);
  memcpy(p + _environment->bufferOutputSize[_environment->currentBufferOutput],
         _environment->bufferOutput[_environment->currentBufferOutput - 1],
         _environment->bufferOutputSize[_environment->currentBufferOutput - 1]);
  _environment->bufferOutput[_environment->currentBufferOutput - 1] = p;
  _environment->bufferOutputSize[_environment->currentBufferOutput - 1] =
      _environment->bufferOutputSize[_environment->currentBufferOutput - 1] +
      _environment->bufferOutputSize[_environment->currentBufferOutput];
  buffered_pop_output(_environment);
}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_buffered_fputs() {

  Environment *environment = test_initialize_environment();
  assert(buffered_fputs(environment, NULL, NULL) == 0);
  assert(buffered_fputs(environment, "test", NULL) == 0);
  assert(environment->bufferOutputSize[environment->currentBufferOutput] == 4);
  assert(memcmp(environment->bufferOutput[environment->currentBufferOutput],
                "test", 4) == 0);
  environment_destroy(environment, 1);
}

int test_buffered_fprintf() {

  Environment *environment = test_initialize_environment();

  buffered_fprintf(environment, NULL, NULL);
  buffered_fprintf(environment, NULL, "test%2.2d", 42);
  assert(environment->bufferOutputSize[environment->currentBufferOutput] == 6);
  assert(memcmp(environment->bufferOutput[environment->currentBufferOutput],
                "test42", 6) == 0);
  environment_destroy(environment, 1);
}

int test_buffered_fwrite() {

  Environment *environment = test_initialize_environment();

  assert(buffered_fwrite(environment, NULL, 0, 0, NULL) == 0);
  assert(buffered_fwrite(environment, NULL, 0, 1, NULL) == 0);
  assert(buffered_fwrite(environment, NULL, 1, 0, NULL) == 0);
  assert(buffered_fwrite(environment, NULL, 1, 1, NULL) == 0);
  assert(buffered_fwrite(environment, "a", 0, 0, NULL) == 0);
  assert(buffered_fwrite(environment, "a", 0, 1, NULL) == 0);
  assert(buffered_fwrite(environment, "a", 1, 0, NULL) == 0);
  assert(buffered_fwrite(environment, "a", 1, 1, NULL) == 1);
  assert(environment->bufferOutputSize[environment->currentBufferOutput] == 1);
  assert(memcmp(environment->bufferOutput[environment->currentBufferOutput],
                "a", 1) == 0);
  environment_destroy(environment, 1);
}

int test_buffered_push_output() {

  Environment *environment = test_initialize_environment();
  assert(environment->currentBufferOutput == 0);
  buffered_push_output(environment);
  assert(environment->currentBufferOutput == 1);
  buffered_push_output(environment);
  assert(environment->currentBufferOutput == 2);
  environment_destroy(environment, 1);
}

int test_buffered_pop_output() {

  Environment *environment = test_initialize_environment();
  assert(environment->currentBufferOutput == 0);
  assert(buffered_fputs(environment, "test", NULL) == 0);
  buffered_push_output(environment);
  assert(environment->currentBufferOutput == 1);
  buffered_push_output(environment);
  assert(environment->currentBufferOutput == 2);
  buffered_pop_output(environment);
  assert(environment->currentBufferOutput == 1);
  buffered_pop_output(environment);
  assert(environment->currentBufferOutput == 0);
  assert(environment->bufferOutputSize[environment->currentBufferOutput] == 4);
  assert(memcmp(environment->bufferOutput[environment->currentBufferOutput],
                "test", 4) == 0);
  environment_destroy(environment, 1);
}

int test_buffered_output() {
  FILE *file = fopen(tmpnam(NULL), "w+b");
  Environment *environment = test_initialize_environment();
  buffered_output(environment, NULL);
  assert(buffered_fputs(environment, "test", NULL) == 0);
  buffered_output(environment, file);
  fflush(file);
  rewind(file);
  char expected[4];
  (void)!fread(&expected[0], 1, 4, file);
  fclose(file);
  assert(memcmp(expected, "test", 4) == 0);
  environment_destroy(environment, 1);
}

int test_buffered_prepend_output() {

  Environment *environment = test_initialize_environment();
  assert(buffered_fputs(environment, "PRIMO", NULL) == 0);
  buffered_push_output(environment);
  assert(buffered_fputs(environment, "SECONDO", NULL) == 0);
  buffered_prepend_output(environment);
  assert(environment->currentBufferOutput == 0);
  assert(environment->bufferOutputSize[environment->currentBufferOutput] == 12);
  assert(memcmp(environment->bufferOutput[environment->currentBufferOutput],
                "SECONDOPRIMO", 12) == 0);
  environment_destroy(environment, 1);
}

int suite_buffered() {

  // buffered_fputs
  test_buffered_fputs();

  // buffered_fprintf
  test_buffered_fprintf();

  // buffered_fwrite
  test_buffered_fwrite();

  // buffered_push_output
  test_buffered_push_output();

  // buffered_pop_output
  test_buffered_pop_output();

  // buffered_output
  test_buffered_output();

  // buffered_prepend_output
  test_buffered_prepend_output();
}

#endif