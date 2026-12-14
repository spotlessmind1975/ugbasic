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

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

extern char OUTPUT_FILE_TYPE_AS_STRING[][16];

/**
 * @brief Link and package the final executable [`to8`]
 *
 * This function constitutes the final linking and packaging phase of the
 * compiler for the `to8` target—specifically the Thomson TO8. Taking
 * the generated 6809E assembly source code and any embedded resources
 * as input, it produces a file in `K7` format, which functions as a
 * cassette/tape medium for loading onto actual hardware or via an
 * emulator. It receives the compilation context, which includes the
 * `to8` target configuration, paths to the 6809E assembly source files
 * and resources, the destination path and options for the output `K7`
 * file, as well as loading/execution addresses and program metadata.
 * It assembles the Motorola 6809E source code and links the necessary
 * resources (such as TO8 graphics/screen data, audio, and other data),
 * assigning them to specific addresses within the system's memory space.
 * It packages the binary code and resources into the block/record structure
 * characteristic of the Thomson TO8 `K7` cassette format. This includes the
 * file/program header, data/memory blocks, checksums/end-of-file delimiters,
 * and the loading or execution addresses required by the system. It adjusts
 * the memory layout, block segmentation, and loading parameters to align
 * with the specific architecture of the Thomson TO8 (including its RAM/ROM
 * map, tape-loading conventions, and graphics/audio resource requirements).
 *
 * @param _environment Pointer to the compilation context/environment,
 * containing the target configuration, active options (such as "10-liner"
 * support or palette preservation), variable/address tables, assembly modules,
 * linker configuration, and the code output buffer.
 */

void target_linkage(Environment *_environment) {

  char commandLine[8 * MAX_TEMPORARY_STORAGE];
  char executableName[MAX_TEMPORARY_STORAGE];
  char listingFileName[MAX_TEMPORARY_STORAGE];

  if (_environment->outputFileType != OUTPUT_FILE_TYPE_K7_ORIGINAL &&
      _environment->outputFileType != OUTPUT_FILE_TYPE_K7_NEW) {
    CRITICAL_UNSUPPORTED_OUTPUT_FILE_TYPE(
        OUTPUT_FILE_TYPE_AS_STRING[_environment->outputFileType]);
  }

  BUILD_SAFE_REMOVE(_environment, _environment->exeFileName);

  BUILD_TOOLCHAIN_ASM6809_GET_EXECUTABLE(_environment, executableName);

  BUILD_TOOLCHAIN_ASM6809_GET_LISTING_FILE(_environment, listingFileName);

  BUILD_TOOLCHAIN_ASM6809EXEC(_environment, "-B", 10240, executableName,
                              listingFileName);

  if (_environment->listingFileName) {

    if (_environment->profileFileName && _environment->profileCycles) {
      if (_environment->executerFileName) {
        sprintf(executableName, "%s", _environment->executerFileName);
      } else if (access("run6809.exe", F_OK) == 0) {
        sprintf(executableName, "%s", "run6809.exe");
      } else {
        sprintf(executableName, "%s", "run6809");
      }

      sprintf(commandLine,
              "\"%s\" -i \"%s\" -R 3000 -b -l 3000 \"%s\" -p \"%s\" %d",
              executableName, _environment->listingFileName,
              _environment->exeFileName, _environment->profileFileName,
              _environment->profileCycles ? _environment->profileCycles
                                          : 1000000);

      if (system_call(_environment, commandLine)) {
        printf("The profiling of assembly program failed.\n\n");
        return;
      };
    }
  }

  if (_environment->outputFileType == OUTPUT_FILE_TYPE_K7_NEW) {
    convertbintok7(_environment);
  } else {
    to8_convertbintok7_original(_environment);
  }
}

static unsigned int sum = 0;
static unsigned char chk = 0;
static unsigned short l;
static int nblock;
static int rest;
static int cnt = 0;
static int frmt(Environment *_environment, char *ptr, char size, char *out) {
  memset(out, 0x20, 11);
  char *point = ".";
  int k = 0, i = 0;
  int p = strcspn(ptr, point);
  if (p == size - 1 || p > 8 || size > 12 || p == 0) {
    CRITICAL_BUILD_INVALID_FILENAME_K7(ptr);
  }
  for (i = 0; i < size; i++) {
    if (i == p)
      k += (8 - p);
    else {
      out[k] = ptr[i];
      k++;
    }
  }
  return 0;
}

// FIX #173
#if (defined(__BYTE_ORDER) && __BYTE_ORDER == __BIG_ENDIAN) ||                 \
    defined(__BIG_ENDIAN__) || defined(__ARMEB__) || defined(__THUMBEB__) ||   \
    defined(__AARCH64EB__) || defined(_MIBSEB) || defined(__MIBSEB) ||         \
    defined(__MIBSEB__)

static void swapen(unsigned short *num) { return *num; }

#else

static void swapen(unsigned short *num) {
  unsigned short swapped;
  swapped = (*num >> 8) | (*num << 8);
  *num = swapped;
}

#endif

static void crc(unsigned char *data, int l, unsigned int *old) {

  cnt += l;
  for (int i = 0; i < l; i++) {
    (*old) += data[i];
  }
}

static unsigned char cmpl(unsigned int n) { return 0x100 - ((unsigned char)n); }

int to8_convertbintok7_original(Environment *_environment) {
  // if(argc==1)
  // {
  // 	printf("Missing arguments !!!!!!\n"
  // 	"bin2k7 source pc128_filename K7_filename\n"
  // 	"load and exec address is set to &H0000.\n"
  // 	"Use offset to load to any address. EX: LOADM\"CASS:\",&H6000 will load
  // starting to &H6000\n"
  // 	);
  // 	return -1;
  // }
  unsigned short start = 0x8100;
  unsigned short size;
  unsigned short runaddr = 0x8100;
  FILE *fr, *fw;
  char nome[12];
  char nomecod[12];
  char source[20];
  char destin[100];

  // Rename the output file into a temporary filename
  char temporaryFileName[MAX_TEMPORARY_STORAGE];
  sprintf(temporaryFileName, "%s.bin", get_temporary_filename(_environment));

  remove(temporaryFileName);

  BUILD_SAFE_MOVE(_environment, _environment->exeFileName, temporaryFileName);

  fr = fopen(temporaryFileName, "rb");
  if (!fr) {
    CRITICAL_CANNOT_OPEN_EXECUTABLE_FILE(temporaryFileName);
    // printf("source file not found!!!!");
    // return -1;
  }

  if (frmt(_environment, "main.exe", strlen("main.exe"), nome)) {
    CRITICAL_BUILD_INVALID_FILENAME_K7("main.exe");
  }

  unsigned char byt;
  unsigned short l;
  unsigned char h[] = {1, 1, 1, 1, 1, 1, 1, 1,    1,
                       1, 1, 1, 1, 1, 1, 1, 0x3c, 0x5a};
  unsigned char h1[] = {1, 0, 0};
  unsigned char h2[] = {1, 0};
  unsigned char n[] = {0x00, 0x10};
  unsigned char n1[] = {0x02, 0x00, 0x00};
  unsigned char end[] = {0xff, 0x02, 0x00};
  unsigned char z = 0;
  unsigned char u = 1;
  unsigned char preend[] = {0xff, 0x00, 0x00};
  fr = fopen(temporaryFileName, "rb");
  // if(argv[3]==NULL)
  // {
  strcopy(destin, _environment->exeFileName);
  // strcat(destin,".K7");
  // }
  // else
  // strcopy(destin,argv[3]);
  fw = fopen(destin, "wb");
  fseek(fr, 0L, SEEK_END);
  size = ftell(fr);
  l = size;
  nblock = floor((size + 12) / 254);
  // printf("n blocks: %d\n",nblock);
  // printf("size: %d\n",size);
  rest = size + 12 - nblock * 254;

  // Fix #187
  unsigned char restByte = (unsigned char)rest;

  rewind(fr);
  swapen(&size);
  swapen(&start);
  swapen(&runaddr);
  fwrite(&h, sizeof(h), 1, fw);
  fwrite(&n, sizeof(n), 1, fw);
  fwrite(&nome, sizeof(nome) - 1, 1, fw);
  fwrite(&n1, 3, 1, fw);
  crc(nome, 11, &sum);
  crc(n1, 1, &sum);

  chk = cmpl(sum);
  sum = 0;
  cnt = 0;
  fwrite(&chk, 1, 1, fw);
  fwrite(&h, sizeof(h), 1, fw);
  if (nblock > 0) {
    fwrite(&h1, sizeof(h1), 1, fw);
  } else {
    fwrite(&u, sizeof(u), 1, fw);
    // Fix #187
    fwrite(&restByte, 1, 1, fw);
    fwrite(&z, sizeof(z), 1, fw);
  }
  cnt++;
  fwrite(&size, sizeof(size), 1, fw);
  fwrite(&start, sizeof(start), 1, fw);
  crc((unsigned char *)&size, sizeof(size), &sum);
  crc((unsigned char *)&start, sizeof(start), &sum);
  for (int i = 0; i < l; i++) {
    if (cnt > 253) {
      nblock--;
      chk = cmpl(sum);
      sum = 0;
      // printf("%d\n",chk);
      fwrite(&chk, 1, 1, fw);
      fwrite(&h, sizeof(h), 1, fw);
      if (nblock > 0)
        fwrite(&h2, sizeof(h2), 1, fw);
      else {
        fwrite(&u, sizeof(u), 1, fw);
        // Fix #187
        fwrite(&restByte, 1, 1, fw);
        // printf("*****\n");
      }
      cnt = 0;
    }
    (void)!fread(&byt, 1, 1, fr);
    crc(&byt, 1, &sum);
    (void)!fwrite(&byt, 1, 1, fw);
  }
  crc((unsigned char *)&preend, 3, &sum);
  fwrite(&preend, 3, 1, fw);
  crc((unsigned char *)&runaddr, 2, &sum);
  fwrite(&runaddr, 2, 1, fw);
  chk = cmpl(sum);
  sum = 0;
  fwrite(&chk, 1, 1, fw);
  fwrite(&h, sizeof(h), 1, fw);
  fwrite(&end, sizeof(end), 1, fw);
  // printf("chk %x rest %x block %d\n",chk,rest,nblock);

  fclose(fr);
  fclose(fw);

  return 0;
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
    environment->exeFileName = strdup("test.k7");
    environment->outputFileType = OUTPUT_FILE_TYPE_K7_NEW;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }

  {
    Environment *environment = test_source_file("PRINT");
    environment->exeFileName = strdup("test.k7");
    environment->outputFileType = OUTPUT_FILE_TYPE_K7_ORIGINAL;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }

  /////////////////////////////

  {
    Environment *environment = test_source_file("PRINT");
    environment->tenLinerRulesEnforced = 1;
    variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
    environment->exeFileName = strdup("test.k7");
    environment->outputFileType = OUTPUT_FILE_TYPE_K7_NEW;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }

  {
    Environment *environment = test_source_file("PRINT");
    environment->tenLinerRulesEnforced = 1;
    variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
    environment->exeFileName = strdup("test.k7");
    environment->outputFileType = OUTPUT_FILE_TYPE_K7_ORIGINAL;
    target_linkage(environment);
    assert(access(environment->exeFileName, F_OK) == 0);
    environment_destroy(environment, 1);
  }
}

#endif
