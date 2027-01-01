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

/**
 * @brief Initiates the compilation process.
 *
 * This function initiates the compilation process within `_environment`: it
 * opens the target file for the generated assembly code, as well as the labels
 * file (if enabled/required), and performs initialization specific to the
 * target architecture. Opening files and initializing the target before code
 * generation begins ensures that any target-specific directives or prologues
 * have access to ready-to-use streams/buffers.
 *
 * @param _environment Pointer to the compilation context/environment, which
 * contains configurations (file names, options such as label generation,
 * selected target), handles/pointers to output files, and the compiler state.
 **/
void begin_compilation(Environment *_environment) {

  _environment->asmFile = fopen(_environment->asmFileName, "wt");
  if (!_environment->asmFile) {
    fprintf(stderr, "Unable to open output file: %s\n",
            _environment->asmFileName);
    exit(EXIT_FAILURE);
  }

  if (_environment->debuggerLabelsFileName) {
    _environment->debuggerLabelsFile =
        fopen(_environment->debuggerLabelsFileName, "wt");
    if (!_environment->debuggerLabelsFile) {
      fprintf(stderr, "Unable to open labels file: %s\n",
              _environment->debuggerLabelsFileName);
      exit(EXIT_FAILURE);
    }
  }

  target_initialization(_environment);
}

/**
 * @brief Concludes the compilation process.
 *
 * The function concludes the compilation process within `_environment` by
 * performing the structural closure of the generated program, final validation
 * of the syntactic/symbolic state, g eneration of deferred modules,
 * finalization and cleanup of resources and the target, updating of linker
 * configuration files, and the final flushing of the output buffer to the
 * assembly file. Issuing a `HALT` or return instruction before processing
 * deferred ASM modules or flushing the final buffer ensures that epilogue code
 * or data is not omitted or placed after the program exit. Since the function
 * returns `void`, issues such as missing labels, unclosed blocks/procedures, or
 * write/configuration errors are handled via exception. This function serves as
 * the natural conclusion to the initialization process started in
 * `begin_compilation`, preparing the assembly output and linker files for the
 * subsequent assembly and linking stages.
 *
 * @param _environment Pointer to the compilation context/environment, which
 * contains the program state, open control structures, tables for
 * labels/variables/timers/memory banks, deferred ASM modules, output buffers,
 * linker files/configurations, and the target assembly file.
 */

void end_compilation(Environment *_environment) {

  if (_environment->hasGameLoop) {
    end_gameloop(_environment);
  }

  if (_environment->anyProtothread) {
    begin_do_loop(_environment);
    run_parallel(_environment);
    end_do_loop(_environment);
  }

  if (_environment->finalReturn) {
    cpu_return(_environment);
  } else {
    halt(_environment);
  }

  Label *first = _environment->referredLabels;
  while (first) {
    if (first->name) {
      if (!label_exists_named(_environment, first->name)) {
        CRITICAL_MISSING_LABEL_NAMED(first->name);
      }
    } else {
      if (!label_exists_numeric(_environment, first->number)) {
        CRITICAL_MISSING_LABEL_NUMBER(first->number);
      }
    }
    first = first->next;
  }

  if (_environment->procedureName) {
    CRITICAL_MISSING_END_PROC(_environment->procedureName);
  }

  if (_environment->conditionals) {

    switch (_environment->conditionals->type) {
    case CT_IF:
      CRITICAL_IF_WITHOUT_ENDIF();
    case CT_SELECT_CASE:
      CRITICAL_SELECT_CASE_WITHOUT_ENDSELECT();
    }
  }

  if (_environment->loops) {

    switch (_environment->loops->type) {
    case LT_DO:
      CRITICAL_DO_WITHOUT_LOOP();
    case LT_WHILE:
      CRITICAL_WHILE_WITHOUT_WEND();
    case LT_REPEAT:
      CRITICAL_REPEAT_WITHOUT_UNTIL();
    case LT_FOR:
    case LT_FOR_MT:
      CRITICAL_FOR_WITHOUT_NEXT();
    case LT_GAMELOOP:
      CRITICAL_BEGIN_GAMELOOP_WITHOUT_END_GAMELOOP();
    }
  }

  if (_environment->readDataUsed) {
    if (!_environment->dataSegment) {
      CRITICAL_READ_WITHOUT_DATA();
    }
  }

  finalize_text_variables(_environment);

  int j = 0;
  for (j = 0; j < MAX_TEMPORARY_STORAGE; ++j) {
    if (_environment->deferredEmbedded[j]) {
      int size = _environment->deferredEmbeddedSize[j];
      char *parsed = malloc((8 * size) + 1);
      memset(parsed, 0, (8 * size) + 1);
      char *line = strtok(_environment->deferredEmbedded[j], "\x0a");
      while (line) {
        _environment->embedResult.line = line;
        _environment->embedResult.conditional = 0;
        _environment->embedResult.lineCount = 0;
        embed_scan_string(line);
        embedparse(_environment);
        if (!_environment->embedResult.conditional) {
          int i;
          for (i = 0; i < _environment->embedResult.current; ++i) {
            if (_environment->embedResult.excluded[i])
              break;
          }
          if (i >= _environment->embedResult.current) {
            if (_environment->embedResult.lineCount) {
              int j = 0;
              for (j = 0; j < _environment->embedResult.lineCount; ++j) {
                strcat(parsed, _environment->embedResult.lines[j]);
                strcat(parsed, "\x0a");
                ((Environment *)_environment)->producedAssemblyLines +=
                    assembly_line_is_a_comment(
                        _environment->embedResult.lines[j])
                        ? 0
                        : 1;
              }
            } else {
              strcat(parsed, line);
              strcat(parsed, "\x0a");
              ((Environment *)_environment)->producedAssemblyLines +=
                  assembly_line_is_a_comment(line) ? 0 : 1;
            }
          }
        }
        line = strtok(NULL, "\x0a");
      }
      free(_environment->deferredEmbedded[j]);
      buffered_fwrite(_environment, parsed, strlen(parsed) - 1, 1,
                      ((Environment *)_environment)->asmFile);
      free(parsed);
      buffered_fputs(_environment, "\n",
                     ((Environment *)_environment)->asmFile);
    }
  }

  every_cleanup(_environment);

  variable_cleanup(_environment);
  dstring_cleanup(_environment);

  target_finalization(_environment);

  if (_environment->configurationFileName) {
    target_linker_setup(_environment);
    fclose(_environment->configurationFile);
  }

  if (_environment->debuggerLabelsFile) {
    fclose(_environment->debuggerLabelsFile);
  }

  buffered_output(_environment, _environment->asmFile);

  fclose(_environment->asmFile);
}

#if !defined(__msx1__)

/**
 * @brief Generate assembly code for expansion memory banks
 *
 * This function generates the assembly code required to make any memory
 * expansions present in the system accessible via memory mapping, within
 * the scope of the compilation/execution context. If the system lacks
 * memory expansions—or if the target handles them using a mechanism
 * other than memory mapping—the function produces no output.
 *  It produces assembly code only when memory expansions exist and
 * the target’s access model relies on memory mapping. If no memory banks
 * are present, or if an alternative access strategy is used, the function
 * returns without modifying the assembly output. It does not return a
 * direct result; any status information or diagnostics remain contained
 * within the `_environment` structure or the backend. It is typically
 * invoked during the target code generation phase, following the
 * registration of variables.
 *
 * @param _environment Pointer to the compilation context/environment, which
 * contains the program state, open control structures, tables for
 * labels/variables/timers/memory banks, deferred ASM modules, output buffers,
 * linker files/configurations, and the target assembly file.
 */
void target_banks_generate(Environment *_environment) {}

#endif

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_begin_compilation() {

  Environment *environment = test_initialize_environment();
  environment->asmFileName = test_temp_name("asm");
  begin_compilation(environment);
  assert(environment->asmFile != NULL);
  assert(environment->debuggerLabelsFile == NULL);
  remove(environment->asmFileName);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->asmFileName = test_temp_name("asm");
  environment->debuggerLabelsFileName = strdup("test.lbl");
  begin_compilation(environment);
  assert(environment->asmFile != NULL);
  assert(environment->debuggerLabelsFile != NULL);
  remove(environment->asmFileName);
  environment_destroy(environment, 1);
}

int test_end_compilation() {

  Environment *environment = test_initialize_environment();
  environment->asmFileName = test_temp_name("asm");
  begin_compilation(environment);
  environment->anyProtothread = 1;
  end_compilation(environment);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->asmFileName = test_temp_name("asm");
  begin_compilation(environment);
  environment->finalReturn = 1;
  end_compilation(environment);
  environment_destroy(environment, 1);
}

int test_target_initialization();
int test_target_finalization();
int test_target_peephole_optimizer();
int test_target_linker_setup();
int test_target_define_audio_check();
int test_target_console_calculate();

#if !defined(__msx1__)

int test_target_banks_generate() {};

#else

int test_target_banks_generate();

#endif

int test_target_vars_emit_constant_integer();

int suite_compiler() {

  // begin_compilation
  test_begin_compilation();

  // end_compilation
  test_end_compilation();

  // target_initialization
  test_target_initialization();

  // target_finalization
  test_target_finalization();

  // target_peephole_optimizer
  test_target_peephole_optimizer();

  // target_linker_setup
  test_target_linker_setup();

  // target_define_audio_check
  test_target_define_audio_check();

  // target_console_calculate
  test_target_console_calculate();

  // target_banks_generate
  test_target_banks_generate();

  // target_vars_emit_constant_integer
  test_target_vars_emit_constant_integer();
}

#endif