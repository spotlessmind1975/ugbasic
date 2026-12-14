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

#include "../../ugbc.h"

extern char OUTPUT_FILE_TYPE_AS_STRING[][16];

/**
 * @brief Link and package the final executable [`sc3000`]
 *
 * This function constitutes the final linking and packaging phase of the
 * compiler for the `sc3000` target—specifically the SEGA SC-3000. Taking
 * the generated Z80 assembly source code and any embedded resources as
 * input, it produces a valid ROM image file for a cartridge, ready for
 * use on actual hardware, a flashcart, or an emulator. It receives the
 * compilation context, which includes the `sc3000` target configuration,
 * paths to Z80 assembly source files and resources, the output `ROM` file
 * path and options, boot addresses/vectors, and program metadata. It
 * assembles the Z80 source code and links resources (such as
 * graphics/tiles/sprites for the TMS9918A, audio, and other data),
 * assigning them to the appropriate addresses and banks within the
 * SEGA SC-3000's address space. It constructs the binary cartridge file
 * (`ROM`) by aligning the code, reset/interrupt vectors, and
 * data/resources according to the memory map expected by the system
 * upon startup (typically starting at `0x0000` or within the cartridge's
 * mapped ROM space). It adapts the binary layout, ROM size/paging, and
 * resource placement to the specific requirements of the SEGA SC-3000
 * (Z80 memory map, system RAM, keyboard/I/O, and graphics/sound resources).
 *
 * @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */
void target_linkage(Environment *_environment) {

  char commandLine[8 * MAX_TEMPORARY_STORAGE];
  char executableName[MAX_TEMPORARY_STORAGE];
  char binaryName[MAX_TEMPORARY_STORAGE];
  char listingFileName[MAX_TEMPORARY_STORAGE];

  BUILD_CHECK_FILETYPE(_environment, OUTPUT_FILE_TYPE_ROM)

  BUILD_SAFE_REMOVE(_environment, _environment->exeFileName);

  BUILD_TOOLCHAIN_Z88DK_GET_EXECUTABLE_Z80ASM(_environment, executableName);

  BUILD_TOOLCHAIN_Z88DK_GET_LISTING_FILE(_environment, listingFileName);

  BUILD_TOOLCHAIN_Z88DK_EXEC(_environment, "sc3000", executableName,
                             listingFileName, "z80");

  char *p;

  if (_environment->listingFileName) {
    strcopy(binaryName, _environment->asmFileName);
    p = strstr(binaryName, ".asm");
    if (p) {
      *(p + 1) = 'l';
      *(p + 2) = 'i';
      *(p + 3) = 's';
      *(p + 4) = 0;
    }
    TRACE2("  renaming %s to %s", binaryName, _environment->listingFileName);
    BUILD_SAFE_MOVE(_environment, binaryName, _environment->listingFileName);
  }

  char pipes[256];

#ifdef _WIN32
  strcopy(pipes, ">nul 2>nul");
#else
  strcopy(pipes, ">/dev/null 2>/dev/null");
#endif

  strcopy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    *(p + 1) = 'o';
    *(p + 2) = 0;
  }
  remove(binaryName);

  strcopy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    *p = 0;
    --p;
    strcat(p, "_code_user.bin");
  }

  FILE *binaryFile = fopen(binaryName, "rb");
  fseek(binaryFile, 0, SEEK_END);
  long size = ftell(binaryFile);
  fseek(binaryFile, 0, SEEK_SET);
  char *part = malloc(size);
  (void)!fread(part, size, 1, binaryFile);
  fclose(binaryFile);

  strcopy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    *p = 0;
    --p;
    strcat(p, ".bin");
  }

  binaryFile = fopen(binaryName, "wb");
  fwrite(part, size, 1, binaryFile);
  fclose(binaryFile);

  strcopy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    *p = 0;
    --p;
    strcat(p, "_data_user.bin");
  }

  binaryFile = fopen(binaryName, "rb");
  fseek(binaryFile, 0, SEEK_END);
  size = ftell(binaryFile);
  fseek(binaryFile, 0, SEEK_SET);
  part = malloc(size);
  (void)!fread(part, size, 1, binaryFile);
  fclose(binaryFile);

  strcopy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    *p = 0;
    --p;
    strcat(p, ".bin");
  }

  binaryFile = fopen(binaryName, "a+b");
  fwrite(part, size, 1, binaryFile);
  fclose(binaryFile);

  remove(_environment->exeFileName);

  BUILD_SAFE_MOVE(_environment, binaryName, _environment->exeFileName);

  if (_environment->listingFileName) {
    strcopy(binaryName, _environment->asmFileName);
    p = strstr(binaryName, ".asm");
    if (p) {
      *p = 0;
      --p;
      strcat(p, ".lis");
      BUILD_SAFE_MOVE(_environment, binaryName, _environment->listingFileName);
    }

    if (_environment->profileFileName && _environment->profileCycles) {
      strcopy(binaryName, _environment->profileFileName);
      if (_environment->executerFileName) {
        sprintf(executableName, "%s", _environment->executerFileName);
      } else if (access("runz80.exe", F_OK) == 0) {
        sprintf(executableName, "%s", "runz80.exe");
      } else {
        sprintf(executableName, "%s", "runz80");
      }

      sprintf(commandLine,
              "\"%s\" -c -p \"%s\" %d -l 0000 \"%s\" -R 0000 -u \"%s\" \"%s\"",
              executableName, binaryName,
              _environment->profileCycles ? _environment->profileCycles
                                          : 1000000,
              _environment->exeFileName, _environment->listingFileName, pipes);

      if (system_call(_environment, commandLine)) {
        printf("The profiling of assembly program failed.\n\n");
        return;
      };
    }
  }

  strcopy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    strcat(p, "_data_user.bin");
  }
  remove(binaryName);

  strcopy(binaryName, _environment->asmFileName);
  p = strstr(binaryName, ".asm");
  if (p) {
    strcat(p, "_code_user.bin");
  }
  remove(binaryName);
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
    environment->exeFileName = strdup("test.rom");
    environment->outputFileType = OUTPUT_FILE_TYPE_ROM;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }

  /////////////////////////////

  {
    Environment *environment = test_source_file("PRINT");
    environment->tenLinerRulesEnforced = 1;
    variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
    environment->exeFileName = strdup("test.rom");
    environment->outputFileType = OUTPUT_FILE_TYPE_ROM;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }
}

#endif
