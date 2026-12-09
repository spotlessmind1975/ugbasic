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
#include <ctype.h>

/**
 * @brief Check if assembly line is a comment (or not)
 *
 * This routine checks whether or not a given assembly line
 * is a comment. Assembly comments begin with a ";", preceded
 * by zero or more spaces or tabs. Any other character or
 * occurrence means the line is considered significant,
 * rather than a comment.
 *
 * @param _line Line to check
 * @return 1 = comment; 0 = assembly
 */
int assembly_line_is_a_comment(const char *_line) {
  if (!*_line) {
    return 1;
  }
  if (*_line == '\r' || *_line == '\n') {
    return 1;
  }
  while (*_line) {
    if (*_line == ' ' || *_line == '\t') {
      ++_line;
    } else if (*_line == ';') {
      return 1;
    } else {
      return 0;
    }
  }
  return 0;
}

/**
 * @brief Look for a substring inside a string, case insensitive.
 *
 * The function searches for the first occurrence of a substring (`_needle`)
 * within a main string (`_haystack`), ignoring the difference between uppercase
 * and lowercase letters (case-insensitive). It is not part of the standard C
 * library (`<string.h>`), but rather a utility function. It replicates the
 * behavior of `strstr` while adding a case-insensitive comparison (similar
 * to `strcasestr` on POSIX/GNU systems).
 *
 * @param _haystack Pointer to the string in which to perform the search
 * (remains unmodified by the function).
 * @param _needle Pointer to the substring to search for (remains unmodified by
 * the function).
 * @return Pointer to the first character in `_x` where the match with `_y`
 * begins, or `NULL` if `_y` is not present in `_x`.
 */
const char *strstrcase(const char *_haystack, const char *_needle) {
  int equal = 0;
  while (*_haystack != '\0' && !equal) {
    if ((*_haystack == *_needle)) {

      int done = 0;
      const char *cX = _haystack, *cY = _needle;

      while (*cX && *cY && !done) {
        if (tolower(*cX) != tolower(*cY)) {
          done = 1;
        } else {
          cX++;
          cY++;
        }
      }

      equal = (*cY == '\0');
    }
    _haystack++;
  }

  return (*_haystack == '\0') ? NULL : _haystack;
}

/**
 * @brief Look for last occurrence inside a string
 *
 * The function searches for the last occurrence of the substring `_needle`
 * within the string `_haystack`. Unlike the standard `strstr` function (which
 * returns a pointer to the first occurrence) or `strrchr` (which searches
 * for the last occurrence of a single character), `strrstr` locates the
 * beginning of the final complete match of a sequence of characters.
 * This function is not part of the ISO C standard or POSIX. It is a utility
 * function.
 *
 * @param _haystack The main string in which to perform the search.
 * @param _needle The substring to search for.
 * @return Pointer to the first character of the last occurrence of `_needle`
 *         found in `_haystack`. Returns `NULL` if `_needle` is not present in
 *         `_haystack` (or if either pointer is `NULL`). If `_needle` is an
 *         empty string, it returns a pointer associated with `_haystack`
 */
const char *strrstr(const char *_haystack, const char *_needle) {
  if (*_needle == '\0')
    return (char *)_haystack;

  char *result = NULL;
  for (;;) {
    char *p = strstr(_haystack, _needle);
    if (p == NULL)
      break;
    result = p;
    _haystack = p + 1;
  }

  return result;
}

/**
 * @brief Replace all occurencies of a string inside another string.
 *
 * This function creates and returns a new, dynamically allocated string
 * obtained by replacing all occurrences of a substring (`_needle`) within an
 * original string (`_haystack`) with a new substring (`_with`). It is not part
 * of the C standard library (`<string.h>`), but it is a common helper function
 * for manipulating strings without modifying the original.
 *
 * @param _haystack The source string in which to search for occurrences
 * (remains unmodified).
 * @param _needle The substring to search for and replace.
 * @param _with The substring to use as a replacement for each occurrence of
 * `_needle`.
 * @return A pointer to a newly allocated string containing the applied
 * replacements, or NULL if _haystack or _needle are either NULL.
 */
char *strreplace(const char *_haystack, const char *_needle,
                 const char *_with) {

  char *result;
  const char *cins;
  char *ins;
  char *tmp;
  int len_needle;
  int len_with;
  int len_front;
  int count;

  if (!_haystack || !_needle)
    return NULL;
  len_needle = strlen(_needle);
  if (len_needle == 0)
    return NULL; // empty rep causes infinite loop during count
  if (!_with)
    _with = "";
  len_with = strlen(_with);

  // count the number of replacements needed
  cins = _haystack;
  for (count = 0; (tmp = strstr(cins, _needle)); ++count) {
    cins = tmp + len_needle;
  }

  tmp = result =
      malloc(strlen(_haystack) + (len_with - len_needle) * count + 1);

  if (!result)
    return NULL;

  // first time through the loop, all the variable are set correctly
  // from here on,
  //    tmp points to the end of the result string
  //    ins points to the next occurrence of _needle in _haystack
  //    _haystack points to the remainder of _haystack after "end of _needle"
  while (count--) {
    ins = strstr(_haystack, _needle);
    len_front = ins - _haystack;
    tmp = strncpy(tmp, _haystack, len_front) + len_front;
    tmp = strcpy(tmp, _with) + len_with;
    _haystack += len_front + len_needle; // move to next "end of _needle"
  }
  strcpy(tmp, _haystack);
  return result;
}

/**
 * @brief Converts a string to uppercase format.
 *
 * The function converts lowercase alphabetic characters in a C string to
 * uppercase, and returns a pointer to a newly allocated string. It is not part
 * of the C standard library (`<string.h>`), but rather a utility function.
 *
 * @param _string A pointer to the input string to be converted to uppercase
 * (the original string remains unmodified).
 * @return Pointer to the converted string (a newly dynamically allocated
 * string), or NULL if _string is NULL.
 */
char *strtoupper(const char *_string) {

  if (!_string)
    return NULL;

  char *target = strdup(_string);

  char *p = target;

  while (*p) {
    *p = toupper(*p);
    ++p;
  }

  return target;
}

/**
 * @brief Extract the final component of a path.
 *
 * The function extracts and returns the filename or the final component from a
 * given path (`_path`), stripping away any preceding directory separators. This
 * function serves as a utility for handling file paths across one or more
 * platforms—accounting for different separators such as `/` or `\`. It is
 * distinct from the POSIX or GNU versions due to its specific implementation
 * and handling of edge cases.
 *
 * @param _path Pointer to the string containing the file or directory path.
 * @return Pointer to the final component of the path, or NULL if the input is
 * invalid.
 */
char *basename(const char *_path) {

  if (!_path)
    return NULL;

  char *target = strdup(_path);

  char *p = strrchr(target, '/');

  if (!p) {
    p = strrchr(target, '\\');
  }

  if (p) {
    return p + 1;
  } else {
    return target;
  }
}

/**
 * @brief Safe copy string in another
 *
 * This function copies a source string (`_source`) into a destination buffer
(`_dest`) without
 * triggering an error if either pointer is `NULL`, and it uses `memmove`
internally rather than
 * a byte-by-byte copy or the standard `strcpy`. It is not part of the C
standard library (`<string.h>`);
 * instead, it is a helper function designed to combine tolerance for null
pointers with safe handling
 * of potentially overlapping memory areas.
 *
 * @param _dest Pointer to the destination buffer.
 * @param _source Pointer to the source string to be copied (remains
unmodified).
 * @return Pointer to the destination (or `NULL` if the copy cannot be
completed,
 *         for instance, if `_dest` is `NULL`)
 */
char *strcopy(char *_dest, const char *_source) {

  if (_dest == NULL || _source == NULL) {
    return NULL;
  }

  memmove(_dest, _source, strlen(_source) + 1);

  return _dest;
}

/**
 * @brief Check if a value matches against a pattern
 *
 * The function uses recursion to check whether the string `_value` matches the
 * wildcard pattern `_pattern`, where `*` represents zero or more arbitrary
 * characters, and `?` represents a single arbitrary character. It returns `1`
 * if there is a match, and `0` otherwise. Unlike full regular expressions, this
 * type of wildcard matching (often called globbing) is used to compare variable
 * names and to expose the feature directly into the language. The
 * implementation is done via recursion, and it proceeds by traversing both
 * `_pattern` and `_value`, evaluating the current character in the pattern on a
 * case-by-case basis.
 *
 * @param _pattern A pattern string containing literal characters, `?` (any
 * single character), and `*` (zero or more arbitrary characters).
 * @param _value The input string to be compared against `_pattern`.
 * @return  `1` if `_value` matches `_pattern`, `0` if it does not (also if
 * parameters are NULL).
 */
int pattern_match(const char *_pattern, const char *_value) {

  if (!_pattern || !_value)
    return 0;

  // If we reach at the end of both strings, we are done
  if (*_pattern == '\0' && *_value == '\0')
    return 1;

  // Make sure that the characters after '*' are present
  // in second string. This function assumes that the first
  // string will not contain two consecutive '*'
  if (*_pattern == '*' && *(_pattern + 1) != '\0' && *_value == '\0')
    return 1;

  // If the first string contains '?', or current characters
  // of both strings match
  if (*_pattern == '?' || *_pattern == *_value)
    return pattern_match(_pattern + 1, _value + 1);

  // If there is *, then there are two possibilities
  // a) We consider current character of second string
  // b) We ignore current character of second string.
  if (*_pattern == '*')
    return pattern_match(_pattern + 1, _value) ||
           pattern_match(_pattern, _value + 1);
  return 0;
}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_assembly_line_is_a_comment_true() {

  char comment1[] = "; hello!";
  char comment2[] = "\t; hello!";
  char comment3[] = "    \t; hello!";

  assert(assembly_line_is_a_comment(comment1) == 1);
  assert(assembly_line_is_a_comment(comment2) == 1);
  assert(assembly_line_is_a_comment(comment3) == 1);
}

int test_assembly_line_is_a_comment_false() {

  char asm1[] = "LDA #42";
  char asm2[] = "LD A, (HL) ; read here";
  char asm3[] = "CMPX #$4200";

  assert(assembly_line_is_a_comment(asm1) == 0);
  assert(assembly_line_is_a_comment(asm2) == 0);
  assert(assembly_line_is_a_comment(asm3) == 0);
}

int test_strstrcase() {

  char string[] = "esempio.midi.MIDI";
  char needle1[] = "mid";
  char needle2[] = "MID";
  char needle3[] = "test";

  assert(strstrcase(string, needle1) != NULL);
  assert(strstrcase(string, needle2) != NULL);
  assert(strstrcase(string, needle3) == NULL);
}

int test_strrstr() {

  char string[] = "esempio.midi.MIDI";
  char needle1[] = "mid";
  char needle2[] = "MID";
  char needle3[] = "test";

  assert(strcmp(strrstr(string, needle1), "midi.MIDI") == 0);
  assert(strcmp(strrstr(string, needle2), "MIDI") == 0);
  assert(strrstr(string, needle3) == NULL);
}

int test_strreplace() {

  assert(strreplace(NULL, NULL, NULL) == NULL);
  assert(strreplace(NULL, NULL, "equal sign (=)") == NULL);
  assert(strreplace(NULL, "OP_ASSIGN", NULL) == NULL);
  assert(strreplace(NULL, "OP_ASSIGN", "equal sign (=)") == NULL);
  assert(strcmp(strreplace("", "OP_ASSIGN", "equal sign (=)"), "") == 0);
  assert(strcmp(strreplace("OP_ASSIGN", "OP_ASSIGN", "equal sign (=)"),
                "equal sign (=)") == 0);
  assert(
      strcmp(strreplace("OP_ASSIGN OP_ASSIGN", "OP_ASSIGN", "equal sign (=)"),
             "equal sign (=) equal sign (=)") == 0);
}

int test_strtoupper() {
  assert(strtoupper(NULL) == NULL);
  assert(strcmp(strtoupper("xAx"), "XAX") == 0);
  assert(strcmp(strtoupper("AAA"), "AAA") == 0);
}

int test_basename() {
  assert(basename(NULL) == NULL);
  assert(strcmp(basename("test.bas"), "test.bas") == 0);
  assert(strcmp(basename("percorso/test.bas"), "test.bas") == 0);
  assert(strcmp(basename("percorso1/percorso2/test.bas"), "test.bas") == 0);
  assert(strcmp(basename("percorso\\test.bas"), "test.bas") == 0);
  assert(strcmp(basename("percorso1\\percorso2\\test.bas"), "test.bas") == 0);
}

int test_strcopy() {
  char dest[] = "hello world";
  assert(strcopy(NULL, NULL) == NULL);
  assert(strcopy(NULL, "test") == NULL);
  assert(strcopy("test", NULL) == NULL);
  assert(strcmp(strcopy(dest, "ciao mondo"), "ciao mondo") == 0);
}

int test_pattern_matching() {

  assert(pattern_match(NULL, NULL) == 0);
  assert(pattern_match(NULL, "xxx") == 0);
  assert(pattern_match("xxx", NULL) == 0);
  assert(pattern_match("xxx", "xxx") == 1);
  assert(pattern_match("tes*", "test") == 1);
  assert(pattern_match("tes*", "texile") == 0);
}

int suite_utils() {

  // assembly_line_is_a_comment
  test_assembly_line_is_a_comment_true();
  test_assembly_line_is_a_comment_false();

  // strstrcase
  test_strstrcase();

  // strrstr
  test_strrstr();

  // strreplace
  test_strreplace();

  // strtoupper
  test_strtoupper();

  // basename
  test_basename();

  // strcopy
  test_strcopy();

  // pattern_matching
  test_pattern_matching();
}

#endif