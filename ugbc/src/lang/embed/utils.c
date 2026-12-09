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

#include "../../ugbc.h"
#include <ctype.h>

extern char targetName[];

/**
 * @brief Resolve actual path (or NULL) to an import path.
 *
 * The function resolves the actual path of a file to be included or imported by
 * searching for it across a sequence of configured directories, in cases where
 * it is not given. In the ugBASICc frontend, this function belongs to the
 * lexical analysis (lexer) phase — rather than the parser — because the
 * inclusion of external files or source code occurs during the reading and
 * expansion of the incoming stream of tokens/characters, well before the
 * syntactic tree is constructed.
 *
 * @param _import_path The path or name of the file to be imported (can be
 *                     absolute, relative, or relative to an include directory.
 *                     It can be NULL to load the one for the current target.
 * @return The effective path of the file, or NULL otherwise.
 */

char *import_file_name(const char *_import_path) {

  char *importDeclaresFilename = malloc(MAX_TEMPORARY_STORAGE);
  if (_import_path) {
    sprintf(importDeclaresFilename, "%s/%s.bas", _import_path, targetName);
  } else {
    sprintf(importDeclaresFilename, "../../imports/%s.bas", targetName);
    if (access(importDeclaresFilename, F_OK) != 0) {
      sprintf(importDeclaresFilename, "../imports/%s.bas", targetName);
    }
    if (access(importDeclaresFilename, F_OK) != 0) {
      sprintf(importDeclaresFilename, "imports/%s.bas", targetName);
    }
    if (access(importDeclaresFilename, F_OK) != 0) {
      return NULL;
    }
  }

  return importDeclaresFilename;
}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_import_file_name() {

  char expected1[MAX_TEMPORARY_STORAGE];
  sprintf(expected1, "imports/%s.bas", targetName);
  char expected2[MAX_TEMPORARY_STORAGE];
  sprintf(expected2, "test/%s.bas", targetName);

  assert(strcmp(import_file_name(NULL), expected1) == 0);
  assert(strcmp(import_file_name("test"), expected2) == 0);
}

int suite_embed_utils() {

  // import_file_name
  test_import_file_name();
}

#endif