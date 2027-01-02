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

/* Common optimizations routines for
   - MOS 6502/6510
   - Motorola 6809
   - Zilog Z80
 */

/****************************************************************************
 * INCLUDE SECTION
 ****************************************************************************/

#include "../../ugbc.h"
#include <stdarg.h>

/****************************************************************************
 * DATA E STRUCTURES SECTION
 ****************************************************************************/

#define PO_TMP_BUF_POOL 128

static struct po_tmp_buf_pool {
  POBuffer buf;
  void *key1;
  int key2;
} po_tmp_buf_pool[PO_TMP_BUF_POOL];

static POVariable *variables;

/****************************************************************************
 * CODE SECTION
 ****************************************************************************/

/* returns an UPPER-cased char */
static inline char _toUpper(char a) {
  return (a >= 'a' && a <= 'z') ? a - 'a' + 'A' : a;
}

/* returns true if char is end of line ? */
static inline int _eol(char c) { return c == '\0' || c == '\n'; }

/* returns true if both char matches */
static inline int _eq(char pat, char txt) {
  return (pat <= ' ') ? (txt <= ' ') : (_toUpper(pat) == _toUpper(txt));
}

/* an integer hash
   https://gist.github.com/badboy/6267743
*/
static unsigned int tmp_buf_hash(unsigned int key) {
  key ^= (key << 17) | (key >> 16);
  return key;
}

/* ensure the buffer can hold len data */
static POBuffer _buf_cap(POBuffer buf, int len) {
  if (len + 1 >= buf->cap) {
    buf->cap = len + 1 + 2 * MAX_TEMPORARY_STORAGE;
    buf->str = realloc(buf->str, buf->cap);
  }
  return buf;
}

/**
 * @brief Allocate a new peephole buffer
 *
 * The function creates and initializes an instance of `POBuffer`, a buffer
 * designed to collect and store strings generated during the analysis performed
 * by the peephole optimizer. If `_size` is non-zero, it preallocates initial
 * space to hold strings; otherwise, it initializes the structure with an empty
 * string.
 *
 * @param _size The requested initial capacity in bytes. If non-zero,
 *    it indicates preallocation; if `0`, the buffer starts as an empty string.
 * @return POBuffer An initialized `POBuffer` instance (returned by value,
 *    ready for use).
 */
POBuffer po_buf_new(int _size) {
  POBuffer buf = malloc(sizeof(*buf));
  if (buf != NULL) {
    buf->len = 0;
    buf->cap = _size + 1;
    buf->str = calloc(buf->cap, 1);
    buf->str[0] = '\0';
  }
  return buf;
}

/**
 * @brief Free a peephole buffer
 *
 * The function is the release/deallocation routine complementary to
 * `po_buf_new`. It frees the memory associated with a buffer used by the
 * peephole optimizer an always returns `NULL`.
 *
 * @param _buf The peephole optimizer buffer to be deallocated.
 * @return POBuffer NULL always
 */
POBuffer po_buf_del(POBuffer _buf) {
  if (_buf != NULL) {
    free(_buf->str);
    _buf->str = NULL;
    _buf->cap = 0;
    _buf->len = 0;
    free(_buf);
  }

  return NULL;
}

/**
 * @brief Append a string to a peephole buffer
 *
 * This function appends the string `_string` to the end of the peephole buffer
 * `_buf`, automatically expanding the memory allocated within the structure
 * whenever the current capacity is insufficient to hold the result.
 * It calculates the total required capacity by summing the current length
 * of the data in `_buf` and the length of `_string` (including the byte for the
 * `\0` terminator). If the available capacity is insufficient, it reallocates
 * the internal memory area and updates the recorded capacity. It copies
 * `_string` starting from the end of the existing text, updates the length, and
 * ensures the buffer remains null-terminated.
 *
 * @param _string A null-terminated (`\0`) C string to be appended to the
 *      existing content of `_buf`.
 * @return POBuffer The updated buffer.
 */
POBuffer po_buf_cat(POBuffer _buf, char *_string) {
  if (_buf != NULL) {
    int len = strlen(_string);
    _buf_cap(_buf, _buf->len + len);
    strcopy(&_buf->str[_buf->len], _string);
    _buf->len += len;
  }
  return _buf;
}

/**
 * @brief Copy a string into a peephole buffer
 *
 * The function copies the string `_string` into the peephole buffer `_buf` —
 * overwriting any previous content (unlike `po_buf_cat`, which appends) —
 * and automatically expands the memory allocated within the structure if
 * the current capacity is insufficient. It determines the length of
 * `_string` (including the null-terminator byte `\0`). If the capacity of
 * `_buf` is less than the required space, it reallocates the internal
 * memory area and updates the recorded capacity. It copies `_string`
 * starting from the beginning of the buffer (replacing any pre-existing
 * data), sets the new length, and ensures the null-terminator `\0` is
 * preserved.
 *
 * @param _buf The destination buffer used by the peephole optimizer; must
 *    be already initialized.
 * @param _string A null-terminated (`\0`) C string to be copied into `_buf`.
 * @return POBuffer The updated buffer.
 */
POBuffer po_buf_cpy(POBuffer _buf, char *_string) {
  if (_buf != NULL)
    _buf->len = 0;
  return po_buf_cat(_buf, _string);
}

/**
 * @brief Append a char to a peephole buffer
 *
 * This function appends a single character `_c` to the end of the peephole
 * buffer `_buf`, automatically expanding the memory allocated within the
 * structure if the available capacity is insufficient. It verifies whether
 * there is enough remaining space for `_c` plus the null terminator (`\0`). If
 * the buffer is full, it reallocates the internal memory and it writes `_c` at
 * the current position, increments the length, and maintains the null
 * terminator (`\0`) if the buffer is treated as a C-style string.
 *
 * @param _buf The destination buffer used by the peephole optimizer; must
 *      be already initialized.
 * @param _c The character to be appended to the current contents of `_buf`.
 * @return POBuffer The updated buffer.
 */
POBuffer po_buf_add(POBuffer buf, char c) {
  if (buf) {
    _buf_cap(buf, buf->len + 1);
    buf->str[buf->len] = c;
    ++buf->len;
    buf->str[buf->len] = '\0';
  }
  return buf;
}

/**
 * @brief Trim a peephole buffer
 *
 * The function performs a trim operation on the peephole buffer `_buf`,
 * removing whitespace characters (spaces, tabs, CR, LF, and the like) from both
 * the beginning and the end of its content. It returns the number of whitespace
 * characters removed from the start of the buffer. It identifies the first
 * non-whitespace character and counts how many initial characters are
 * discarded (this count is the return value). It identifies the last
 * non-whitespace character and removes or truncates any trailing whitespace
 * characters. It shifts the remaining content to the beginning of the buffer,
 * and it updates the recorded length, and repositions the `\0` terminator.
 *
 * @param _buf The peephole buffer on which to perform an in-place removal
 *    of leading and trailing whitespace.
 * @return int The number of whitespace characters removed from the beginning
 *    of the buffer.
 */
int po_buf_trim(POBuffer _buf) {

  if (_buf->len <= 1) {
    return 0;
  }

  char *p = _buf->str;
  char *q = _buf->str + _buf->len - 1;
  while ((p - _buf->str) < _buf->len) {
    if (!((*p == ' ') || (*p == '\n') || (*p == '\r') || (*p == 13) ||
          (*p == 10) || (*p == '\t'))) {
      break;
    };
    ++p;
  }
  while (q > p) {
    if (!((*q == ' ') || (*q == 10) || (*q == 13) || (*q == '\t'))) {
      break;
    };
    --q;
  }
  *(q + 1) = 0;
  unsigned long realLen = (q - p) + 1;
  if (p != _buf->str) {
    memmove(_buf->str, p, realLen);
  }
  _buf->len = realLen;
  *(_buf->str + realLen) = 0;
  return p - _buf->str;
}

/**
 * @brief Compare two peephole buffers
 *
 * The function compares two peephole buffers (`_buf1` and `_buf2`) and returns
 * `-1`/`+1` lexicographical ordering typical of `strcmp`.
 *
 * @param _buf1 The first peephole buffer to compare.
 * @param _buf2 The second peephole buffer to compare.
 * @return int `0` if the two buffers are identical; `-1`/`+1` if they differ.
 */
int po_buf_cmp(POBuffer _buf1, POBuffer _buf2) {
  if (_buf1)
    return _buf2 ? strcmp(_buf1->str, _buf2->str) : 1;
  else
    return -1;
}

/**
 * @brief Compare two peephole buffers (using peephole rules)
 *
 * The function compares two peephole buffers (`_buf1` and `_buf2`) and returns
 * `-1`/`+1` lexicographical ordering typical of `strcmp`.
 *
 * @param _buf1 The first peephole buffer to compare.
 * @param _buf2 The second peephole buffer to compare.
 * @return int `0` if the two buffers are identical; `-1`/`+1` if they differ.
 */
int po_buf_strcmp(POBuffer _buf1, POBuffer _buf2) {
  char *s = _buf1->str, *t = _buf2->str;

  while (!_eol(*s) && !_eol(*t) && _eq(*s, *t)) {
    ++s;
    ++t;
  }
  return _eol(*s) && _eol(*t) ? 0 : _eol(*s) ? 1 : -1;
}

/**
 * @brief Print a formatted string on peephole buffer
 *
 * The function formats a string according to `printf` syntax (using variadic
 * arguments `...` and a format string `_fmt`) and writes it into the peephole
 * buffer `_buf`, automatically expanding the memory allocated within the
 * structure whenever necessary.
 * @param _buf The destination buffer used by the peephole optimizer; must
 *      be pre-initialized.
 * @param _fmt A `printf`-style format string (containing specifiers such as
 *      `%s`, `%d`, `%x`, etc.).
 * @param ... Arguments corresponding to the placeholders present in `_fmt`.
 * @return POBuffer The updated buffer
 */
#ifdef __GNUC__
POBuffer po_buf_printf(POBuffer _buf, const char *_fmt, ...)
    __attribute__((format(printf, 2, 3)));
#endif
POBuffer po_buf_printf(POBuffer _buf, const char *_fmt, ...) {
  va_list ap;
  va_start(ap, _fmt);
  po_buf_vprintf(_buf, _fmt, ap);
  va_end(ap);
  return _buf;
}

/**
 * @brief Print a formatted string on peephole buffer
 *
 * The function formats a string according to `printf` syntax (using variadic
 * arguments `...` and a format string `_fmt`) and writes it into the peephole
 * buffer `_buf`, automatically expanding the memory allocated within the
 * structure whenever necessary.
 * @param _buf The destination buffer used by the peephole optimizer; must
 *      be pre-initialized.
 * @param _fmt A `printf`-style format string (containing specifiers such as
 *      `%s`, `%d`, `%x`, etc.).
 * @param _ap Arguments corresponding to the placeholders present in `_fmt`.
 * @return POBuffer The updated buffer
 */
POBuffer po_buf_vprintf(POBuffer _buf, const char *_fmt, va_list _ap) {
  if (_buf != NULL) {
    int len = 0, avl;
    do {
      _buf_cap(_buf, _buf->len + len);
      avl = _buf->cap - _buf->len;
      len = vsnprintf(&_buf->str[_buf->len], avl, _fmt, _ap);
    } while (len >= avl);
    _buf->len += len;
  }
  return _buf;
}

/**
 * @brief Read a line from file into a peephole buffer
 *
 * This function reads a line from the stream `_f`—following semantics similar
 * to `fgets`—and loads it into the peephole buffer `_buf`. It automatically
 * expands the memory allocated within the structure if the line exceeds the
 * current capacity. Unlike standard `fgets` (which stops at a fixed limit `n -
 * 1` imposed by the caller), this function reads until a `\n` or `EOF` is
 * encountered, incrementally reallocating `_buf` if the line exceeds its
 * current
 *
 * @param _buf The destination buffer used by the peephole optimizer; must be
 *        pre-initialized.
 * @param _f A pointer to the input file/stream from which the line is to be
 * read.
 * @return POBuffer The updated buffer.
 */
POBuffer po_buf_fgets(POBuffer _buf, FILE *_f) {
  int c;

  po_buf_cpy(_buf, "");

  while ((c = fgetc(_f)) != EOF) {
    po_buf_add(_buf, (char)c);
    if (c == '\n')
      break;
  }

  return _buf;
}

/**
 * @brief Create (and track) a temporary peephole buffer
 *
 * This function creates (or retrieves, if it already exists) a temporary buffer
 * for the peephole optimizer and tracks it using an associative mechanism
 * indexed by the key pair `(_key1, _key2)`. This allows the caller to
 * re-associate the same temporary buffer with an entity or context that has
 * been processed previously, without duplicating allocations or losing the
 * reference. The function checks the composite key `(_key1, _key2)` against the
 * temporary buffers that have already been created. If a matching entry exists,
 * it returns the associated `POBuffer`; otherwise, it allocates a new one
 * (similar to `po_buf_new`), registers it in the table, and returns it. The
 * registry allows the buffer to be retrieved between successive phases of
 * peephole analysis and cleared in its entirety at the end of a pass or upon
 * completion of the compilation process.
 *
 * @param _key1 First identification key
 * @param _key2 Second identification key
 * @return POBuffer The temporary buffer associated with the pair `(_key1,
 *      _key2)` (either a newly registered instance or an existing, tracked
 *      instance).
 */
POBuffer po_buf_tmp(void *_key1, unsigned int _key2) {
  int hash = tmp_buf_hash(((intptr_t)_key1) * 31 + _key2) % PO_TMP_BUF_POOL;
  struct po_tmp_buf_pool *tmp = &po_tmp_buf_pool[hash];
  int count = 0;

  while (tmp->buf != NULL && (tmp->key1 != _key1 || tmp->key2 != _key2)) {
    ++count;
    if (++tmp == &po_tmp_buf_pool[PO_TMP_BUF_POOL]) {
      tmp = po_tmp_buf_pool;
    }
  }

  if (tmp->buf == NULL) {
    if (count == PO_TMP_BUF_POOL) {
      fprintf(stderr, "PO_TMP_BUF_POOL to short\n");
      exit(-1);
    }
    tmp->buf = po_buf_new(0);
    tmp->key1 = _key1;
    tmp->key2 = _key2;
  }

  return tmp->buf;
}

/**
 * @brief Destroy a temporary peephole buffer
 *
 * This function is a cleanup/release routine that complements `po_buf_tmp`;
 * it removes the peephole optimizer's temporary buffer(s) associated with a
 * previously created key, `_key1`, from the associative registry and
 * deallocates the memory. No value returned; the side effect is the freeing of
 * memory and the removal of the entry/entries from the associative mechanism.
 * It locates the entries associated with `_key1` within the temporary buffer
 * table/registry. It releases the memory associated with the `POBuffer`
 * (similar to `po_buf_del`) to prevent memory leaks. It deletes the reference
 * from the associative structure so that subsequent calls to `po_buf_tmp` do
 * not return a pointer that has already been freed.
 *
 * @param _key1 The primary key previously used in `po_buf_tmp`.
 */
void po_buf_tmp_destroy(void *key1) {
  struct po_tmp_buf_pool *tmp = &po_tmp_buf_pool[0];
  for (; tmp != &po_tmp_buf_pool[PO_TMP_BUF_POOL]; ++tmp) {
    if (tmp->key1 == key1)
      tmp->buf = po_buf_del(tmp->buf);
  }
}

/**
 * @brief Matches a string inside a peephole buffer with a given pattern
 *
 * This function performs a match between the peephole buffer `_buf` and
 * a string `_pattern`, extracting any substrings or captures identified
 * by the pattern and assigning them to the variables passed via the
 * variadic argument list (`...`). It returns a `POBuffer` if all matched
 * and an null buffer if no match occurs:
 *  - ' ' maches anything <= ' ' (eg 'r', \n', '\t' or ' ' )
 *  - '*' matches up to the next one in the pattern.
 * Matched content is copied into buffers passed as varargs. If
 * a passed variable is NULL the matched content corresponding
 * to it is not copied. It returns the last matched '*' or the buffer if
 * pattern is fully matched, or NULL otherwise meaning "no match".
 *
 * @param _buf The input peephole buffer to be checked against the pattern.
 * @param _pattern The expression or template used for matching (e.g.,
 *    containing wildcards, tokens, or capture placeholders for *peephole*
 *    rules).
 * @param ... Output pointers/variables
 * @return POBuffer The buffer resulting from the matching operation.
 */
POBuffer po_buf_match(POBuffer _buf, const char *_pattern, ...) {
  POBuffer ret = _buf;
  const char *s = _buf->str, *p = _pattern;
  va_list ap;

  va_start(ap, _pattern);

  while (!_eol(*s) && *p) {
    if (*p == ' ') {
      while (*p == ' ')
        ++p;
      if (!_eq(' ', *s)) {
        ret = NULL;
        break;
      }
      while (!_eol(*s) && _eq(' ', *s))
        ++s;
    } else if (*p == '^') {
      ++p;
      while (!_eol(*s) && !_eq(*p, *s))
        ++s;
      if (!_eq(*p, *s)) {
        ret = NULL;
        break;
      }
    } else if (*p == '*') {
      if (*(p + 1) == '*') {
        if (*s != '*') {
          ret = NULL;
          break;
        }
        ++p;
        ++p;
        ++s;
        continue;
      }
      POBuffer m = va_arg(ap, POBuffer);
      ++p;
      if (m != NULL) {
        ret = po_buf_cpy(m, "");
      }
      while (!_eol(*s) && !_eq(*p, *s))
        po_buf_add(m, *s++);
      if (!_eq(*p, *s)) {
        ret = NULL;
        break;
      }
    } else if (_toUpper(*s++) != _toUpper(*p++)) {
      ret = NULL;
      break;
    }
  }

  va_end(ap);

  return *p == '\0' ? ret : NULL;
}

/**
 * @brief Is peephole buffer an hexadecimal number?
 *
 * @param _buf Buffer to check
 * @return int 0 if is a not hexadecimal, 1 if it is hexadecimal
 */
int po_buf_is_hex(POBuffer _buf) {
  char *s = _buf->str;

  while (!_eol(*s)) {
    if (((*s) < '0' || (*s) > '9') && ((*s) < 'a' || (*s) > 'f') &&
        ((*s) < 'A' || (*s) > 'Z'))
      return 0;
    ++s;
  }
  return 1;
}

/**
 * @brief Initialize peephole variable statistics
 */
void po_var_init() { variables = NULL; }

/**
 * @brief Register a peephole variable
 *
 * This function registers a variable within the peephole optimizer
 * for the purpose of tracking its usage (reads, writes, liveness,
 * dependencies) and evaluating potential optimizations, such as dead
 * code elimination, constant/copy propagation, or instruction reordering.

 * @return POVariable* Pointer to the descriptor of the registered
 *  variable.
 * @param _name The symbolic name or identifier of the variable, register,
 *    or label to be tracked.
 */
POVariable *po_var_register(char *_name) {
  POVariable *variable = malloc(sizeof(POVariable));
  memset(variable, 0, sizeof(POVariable));
  variable->name = strdup(_name);
  variable->next = variables;
  variables = variable;
  return variable;
}

/**
 * @brief Find a registered peephole variable
 *
 * This function performs a read-only search within the peephole optimizer's
 * variable registry to locate the entry associated with the name `_name`.
 * If found, it returns a pointer to the corresponding `POVariable` structure;
 * otherwise (or if the symbol is not registered), it returns `NULL`.
 *
 * @param _name The symbolic name of the variable, register, or label to search
 * for.
 * @return POVariable* Pointer to the `POVariable` structure found in the
 *      registry, or `NULL` if it is absent (or in the event of invalid input).
 */
POVariable *po_var_find(char *_name) {
  POVariable *variable = variables;
  while (variable) {
    if (strcmp(_name, variable->name) == 0) {
      return variable;
    }
    variable = variable->next;
  }
  return NULL;
}

/**
 * @brief Find (or register) a peephole variable
 *
 * This function performs a read-only search within the peephole optimizer's
 * variable registry to locate the entry associated with the name `_name`.
 * If found, it returns a pointer to the corresponding `POVariable` structure;
 * otherwise (or if the symbol is not registered), it will register the symbol.
 *
 * @param _name The symbolic name of the variable, register, or label to search
 * for.
 * @return POVariable* Pointer to the `POVariable` structure found (or
 * registered) in the registry.
 */
POVariable *po_var_lookup(char *_name) {
  POVariable *variable = po_var_find(_name);
  if (variable) {
    return variable;
  } else {
    return po_var_register(_name);
  }
}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_po_buf_new() {

  {
    POBuffer buf = po_buf_new(0);
    char *expected = calloc(1, 1);
    assert(buf->len == 0);
    assert(buf->cap == 1);
    assert(memcmp(buf->str, expected, 1) == 0);
  }

  {
    POBuffer buf = po_buf_new(42);
    char *expected = calloc(42, 1);
    assert(buf->len == 0);
    assert(buf->cap == 43);
    assert(memcmp(buf->str, expected, 42) == 0);
  }
}

int test_po_buf_del() {

  {
    POBuffer buf = po_buf_new(0);
    assert(po_buf_del(buf) == NULL);
  }
}

int test_po_buf_cat() {

  {
    POBuffer buf = po_buf_new(0);
    POBuffer buf2 = po_buf_cat(buf, "test");
    POBuffer buf3 = po_buf_cat(buf2, "42");
    assert(strcmp(buf3->str, "test42") == 0);
  }
}

int test_po_buf_cpy() {

  {
    POBuffer buf = po_buf_new(0);
    POBuffer buf2 = po_buf_cpy(buf, "test");
    POBuffer buf3 = po_buf_cpy(buf2, "42");
    assert(strcmp(buf3->str, "42") == 0);
  }
}

int test_po_buf_add() {

  {
    POBuffer buf = po_buf_new(0);
    POBuffer buf2 = po_buf_cpy(buf, "test");
    POBuffer buf3 = po_buf_add(buf2, '4');
    POBuffer buf4 = po_buf_add(buf3, '2');
    assert(strcmp(buf4->str, "test42") == 0);
  }
}

int test_po_buf_trim() {

  {
    POBuffer buf = po_buf_new(0);
    POBuffer buf2 = po_buf_cpy(buf, "  test  ");
    assert(po_buf_trim(buf2) == 2);
    assert(strcmp(buf2->str, "test") == 0);
  }
}

int test_po_buf_cmp() {

  {
    POBuffer buf1 = po_buf_new(0);
    POBuffer buf2 = po_buf_cpy(buf1, "test");
    POBuffer buf3 = po_buf_new(0);
    POBuffer buf4 = po_buf_cpy(buf3, "test");
    assert(po_buf_cmp(buf2, buf4) == 0);
  }

  {
    POBuffer buf1 = po_buf_new(0);
    POBuffer buf2 = po_buf_cpy(buf1, "testX");
    POBuffer buf3 = po_buf_new(0);
    POBuffer buf4 = po_buf_cpy(buf3, "testY");
    assert(po_buf_cmp(buf2, buf4) != 0);
  }
}

int test_po_buf_strcmp() {

  {
    POBuffer buf1 = po_buf_new(0);
    POBuffer buf2 = po_buf_cpy(buf1, "test");
    POBuffer buf3 = po_buf_new(0);
    POBuffer buf4 = po_buf_cpy(buf3, "test");
    assert(po_buf_strcmp(buf2, buf4) == 0);
  }

  {
    POBuffer buf1 = po_buf_new(0);
    POBuffer buf2 = po_buf_cpy(buf1, "testX");
    POBuffer buf3 = po_buf_new(0);
    POBuffer buf4 = po_buf_cpy(buf3, "testY");
    assert(po_buf_strcmp(buf2, buf4) != 0);
  }
}

int test_po_buf_printf() {

  {
    POBuffer buf1 = po_buf_new(0);
    POBuffer buf2 = po_buf_printf(buf1, "%d", 42);
    POBuffer buf3 = po_buf_new(0);
    POBuffer buf4 = po_buf_cpy(buf3, "42");
    assert(po_buf_strcmp(buf2, buf4) == 0);
  }
}

int test_po_buf_vprintf() {}

int test_po_buf_fgets() {

  {
    char *testFileName = test_write_file("asm", "LDA #42");
    FILE *handle = fopen(testFileName, "rb");
    POBuffer buf1 = po_buf_new(0);
    POBuffer buf2 = po_buf_new(0);
    POBuffer buf3 = po_buf_cpy(buf2, "LDA #42");
    po_buf_fgets(buf1, handle);
    fclose(handle);
    assert(po_buf_cmp(buf1, buf3) == 0);
    remove(testFileName);
  }
}

int test_po_buf_tmp() {

  {
    POBuffer buf1 = po_buf_tmp("TEST", 42);
    po_buf_tmp_destroy(buf1);
  }

  {
    POBuffer buf1 = po_buf_tmp("TEST", 21);
    POBuffer buf2 = po_buf_tmp("TEST", 21);
    po_buf_tmp_destroy(buf1);
    po_buf_tmp_destroy(buf2);
  }

  {
    POBuffer buf1 = po_buf_tmp("TEST", 52);
    POBuffer buf2 = po_buf_tmp("TEST", 62);
    po_buf_tmp_destroy(buf1);
    po_buf_tmp_destroy(buf2);
  }

  {
    POBuffer buf1 = po_buf_tmp("TEST2", 72);
    POBuffer buf2 = po_buf_tmp("TEST", 82);
    po_buf_tmp_destroy(buf1);
    po_buf_tmp_destroy(buf2);
  }

  {
    POBuffer buf1 = po_buf_tmp("TEST2", 92);
    POBuffer buf2 = po_buf_tmp("TEST", 92);
    po_buf_tmp_destroy(buf1);
    po_buf_tmp_destroy(buf2);
  }
}

int test_po_buf_tmp_destroy() {

  {
    POBuffer buf1 = po_buf_tmp("TEST", 42);
    assert(buf1 != NULL);
  }

  {
    POBuffer buf1 = po_buf_tmp("TEST", 21);
    POBuffer buf2 = po_buf_tmp("TEST", 21);
    assert(buf1 == buf2);
  }

  {
    POBuffer buf1 = po_buf_tmp("TEST", 52);
    POBuffer buf2 = po_buf_tmp("TEST", 62);
    assert(buf1 != buf2);
  }

  {
    POBuffer buf1 = po_buf_tmp("TEST2", 72);
    POBuffer buf2 = po_buf_tmp("TEST", 82);
    assert(buf1 != buf2);
  }

  {
    POBuffer buf1 = po_buf_tmp("TEST2", 92);
    POBuffer buf2 = po_buf_tmp("TEST", 92);
    assert(buf1 != buf2);
  }
}

int test_po_buf_match() {

  {
    POBuffer buf1 = po_buf_new(0);
    POBuffer buf2 = po_buf_cpy(buf1, "PROVA DI TESTO");
    POBuffer buf3 = po_buf_new(0);
    assert(po_buf_match(buf1, "PROVETTA") == NULL);
    assert(po_buf_match(buf1, "PROVA DI TESTO") != NULL);
    assert(po_buf_match(buf1, "PROVA * TESTO", buf3) != NULL);
  }
}

int test_po_buf_is_hex() {

  {
    POBuffer buf1 = po_buf_new(0);
    POBuffer buf2 = po_buf_cpy(buf1, "42ff");
    POBuffer buf3 = po_buf_new(0);
    POBuffer buf4 = po_buf_cpy(buf3, "pippo");
    assert(po_buf_is_hex(buf2) == 1);
    assert(po_buf_is_hex(buf4) == 0);
  }
}

int test_po_var_init() {

  {
    variables = calloc(1, 1);
    po_var_init();
    assert(variables == NULL);
  }
}

int test_po_var_register() {
  {
    po_var_init();
    POVariable *variable = po_var_register("PROVA");
    assert(variables != NULL);
    assert(variables->next == NULL);
    assert(strcmp(variable->name, "PROVA") == 0);
    assert(variables == variable);
  }
}

int test_po_var_find() {
  {
    po_var_init();
    POVariable *variable = po_var_register("PROVA");
    assert(po_var_find("PROVA2") == NULL);
    assert(po_var_find("PROVA") != NULL);
  }
}

int test_po_var_lookup() {
  {
    po_var_init();
    POVariable *variable = po_var_register("PROVA");
    assert(po_var_lookup("PROVA") != NULL);
    assert(po_var_lookup("PROVA2") != NULL);
  }
}

int suite_peephole() {

  // po_buf_new
  test_po_buf_new();

  // po_buf_del
  test_po_buf_del();

  // po_buf_cat
  test_po_buf_cat();

  // po_buf_cpy
  test_po_buf_cpy();

  // po_buf_add
  test_po_buf_add();

  // po_buf_trim
  test_po_buf_trim();

  // po_buf_cmp
  test_po_buf_cmp();

  // po_buf_strcmp
  test_po_buf_strcmp();

  // po_buf_printf
  test_po_buf_printf();

  // po_buf_vprintf
  test_po_buf_vprintf();

  // po_buf_fgets
  test_po_buf_fgets();

  // po_buf_tmp
  test_po_buf_tmp();

  // po_buf_tmp_destroy
  test_po_buf_tmp_destroy();

  // po_buf_match
  test_po_buf_match();

  // po_buf_is_hex
  test_po_buf_is_hex();

  // po_var_init
  test_po_var_init();

  // po_var_register
  test_po_var_register();

  // po_var_find
  test_po_var_find();

  // po_var_lookup
  test_po_var_lookup();
}

#endif