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

#include "../../ugbc.h"

/****************************************************************************
 * CODE SECTION
 ****************************************************************************/

extern char OUTPUT_FILE_TYPE_AS_STRING[][16];

void generate_prg(Environment *_environment) {

  char commandLine[8 * MAX_TEMPORARY_STORAGE];
  char executableName[MAX_TEMPORARY_STORAGE];
  char listingFileName[MAX_TEMPORARY_STORAGE];

  BUILD_SAFE_REMOVE(_environment, _environment->exeFileName);

  BUILD_TOOLCHAIN_CC65_GET_EXECUTABLE(_environment, executableName);

  BUILD_TOOLCHAIN_CC65_GET_LISTING_FILE(_environment, listingFileName);

  BUILD_TOOLCHAIN_CC65_EXEC(_environment, "c64", executableName,
                            listingFileName, "");

  char objectFileName[MAX_TEMPORARY_STORAGE];
  strcopy(objectFileName, _environment->asmFileName);
  char *p = strstr(objectFileName, ".asm");
  if (p) {
    strcopy(p, ".o");
    remove(objectFileName);
  }

  if (_environment->listingFileName) {

    if (_environment->profileFileName && _environment->profileCycles) {
      if (_environment->executerFileName) {
        sprintf(executableName, "%s", _environment->executerFileName);
      } else if (access("run6502.exe", F_OK) == 0) {
        sprintf(executableName, "%s", "run6502.exe");
      } else {
        sprintf(executableName, "%s", "run6502");
      }

      sprintf(commandLine,
              "\"%s\" -X 0000 -R 080d -l 07ff \"%s\" -u \"%s\" -p \"%s\" %d",
              executableName, _environment->exeFileName,
              _environment->listingFileName, _environment->profileFileName,
              _environment->profileCycles ? _environment->profileCycles
                                          : 1000000);

      if (system_call(_environment, commandLine)) {
        printf("The profiling of assembly program failed.\n\n");
        return;
      };
    }
  }
}

void generate_d64(Environment *_environment) {

  FILE *prgHandle = fopen(_environment->exeFileName, "rb");
  fseek(prgHandle, 0, SEEK_END);
  int prgSize = ftell(prgHandle);
  fseek(prgHandle, 0, SEEK_SET);
  unsigned char *prgContent = malloc(prgSize);
  (void)!fread(prgContent, prgSize, 1, prgHandle);
  fclose(prgHandle);

  char d64FileName[MAX_TEMPORARY_STORAGE];
  strcopy(d64FileName, _environment->exeFileName);
  char *p = strstr(d64FileName, ".d64");
  if (!p) {
    strcat(d64FileName, ".d64");
  }

  remove(d64FileName);

  Storage *storage = _environment->storage;

  if (!storage) {
    D64Handle *handle = d64_create(CBMDOS);
    d64_write_file(handle, "MAIN", FT_PRG, prgContent, prgSize);
    d64_output(handle, d64FileName);
    d64_free(handle);
    if (_environment->outputGeneratedFiles) {
      printf("%s\n", d64FileName);
    }
  } else {
    int i = 0;
    while (storage) {
      D64Handle *handle = d64_create(CBMDOS);
      if (i == 0) {
        d64_write_file(handle, "MAIN", FT_PRG, prgContent, prgSize);
      }
      FileStorage *fileStorage = storage->files;
      while (fileStorage) {
        int size;
        char *buffer;
        if (fileStorage->content && fileStorage->size) {
          size = fileStorage->size + 2;
          buffer = malloc(size);
          memset(buffer, 0, size);
          memcpy(&buffer[2], fileStorage->content, fileStorage->size);
        } else {
          FILE *file = fopen(fileStorage->sourceName, "rb");
          if (!file) {
            CRITICAL_DLOAD_MISSING_FILE(fileStorage->sourceName);
          }
          fseek(file, 0, SEEK_END);
          size = ftell(file);
          fseek(file, 0, SEEK_SET);
          buffer = malloc(size + 2);
          memset(buffer, 0, size + 2);
          (void)!fread(&buffer[2], size, 1, file);
          fclose(file);
          size += 2;
        }
        d64_write_file(handle, fileStorage->targetName, FT_PRG, buffer, size);
        fileStorage = fileStorage->next;
      }
      char buffer[MAX_TEMPORARY_STORAGE];
      char filemask[MAX_TEMPORARY_STORAGE];
      strcopy(filemask, d64FileName);
      char *basePath = find_last_path_separator(filemask);
      if (basePath) {
        ++basePath;
        *basePath = 0;
        if (storage->fileName) {
          strcat(basePath, storage->fileName);
        } else {
          strcat(basePath, "disk%d.d64");
        }
      } else {
        if (storage->fileName) {
          strcopy(filemask, storage->fileName);
        } else {
          strcopy(filemask, "disk%d.d64");
        }
      }
      sprintf(buffer, filemask, i);
      if (!strstr(buffer, ".d64")) {
        strcat(buffer, ".d64");
      }
      d64_output(handle, buffer);
      if (_environment->outputGeneratedFiles) {
        printf("%s\n", buffer);
      }
      d64_free(handle);
      storage = storage->next;
      ++i;
    }
  }
}

/**
 * @brief Link and package the final executable [`c64`]
 *
 * This function constitutes the final linking and packaging
 * phase of the compiler for the Commodore 64 (`c64`) target.
 * Taking the generated assembly source code and any embedded
 * resources as input, it produces the final executable or a
 * disk image ready for use on actual hardware or an emulator.
 * It receives the compilation context, which includes the `c64`
 * target configuration, paths to source files and resources,
 * output format options (`PRG` or `D64`), startup addresses/modes,
 * and program metadata. It assembles the source code and links
 * resources (graphics, audio, data) by assigning them specific
 * memory addresses within the Commodore 64's memory space.
 * It creates a native Commodore binary file (`PRG`) by prefixing
 * the data/code with a 2-byte header containing the load address in
 * little-endian format (`lo`, `hi`), as required by the Commodore
 * loader. It produces a `D64` disk image file (for Commodore
 * 1541/1571 drives), managing the track-and-sector structure,
 * the BAM (Block Availability Map), and the disk directory into
 * which the `PRG` file is placed. It aligns the packaging and
 * loading/execution parameters with the specific requirements of
 * the Commodore 64 (such as the base load address and the
 * handling of C64-specific memory modes or areas, distinct
 * from other 8-bit Commodore systems).
 *
 * @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */

void target_linkage(Environment *_environment) {

  switch (_environment->outputFileType) {
  case OUTPUT_FILE_TYPE_PRG:
    generate_prg(_environment);
    break;
  case OUTPUT_FILE_TYPE_D64:
    generate_prg(_environment);
    generate_d64(_environment);
    break;
  default:
    CRITICAL_UNSUPPORTED_OUTPUT_FILE_TYPE(
        OUTPUT_FILE_TYPE_AS_STRING[_environment->outputFileType]);
  }
}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_target_linkage() {

  {
    Environment *environment = test_source_file("PRINT");
    environment->exeFileName = strdup("test.prg");
    environment->outputFileType = OUTPUT_FILE_TYPE_PRG;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }

  {
    Environment *environment = test_source_file("PRINT");
    environment->exeFileName = strdup("test.d64");
    environment->outputFileType = OUTPUT_FILE_TYPE_D64;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }

  /////////////////////////////

  {
    Environment *environment = test_source_file("PRINT");
    environment->tenLinerRulesEnforced = 1;
    variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
    environment->exeFileName = strdup("test.prg");
    environment->outputFileType = OUTPUT_FILE_TYPE_PRG;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }

  {
    Environment *environment = test_source_file("PRINT");
    environment->tenLinerRulesEnforced = 1;
    variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
    environment->exeFileName = strdup("test.d64");
    environment->outputFileType = OUTPUT_FILE_TYPE_D64;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }
}

#endif
