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
 * @brief Target initialization (`msx1`)
 *
 * This function for the `msx1` target (MSX standard) configures the
 * compilation environment and reference parameters for generating
 * executable code for MSX systems. It prepares the Z80 CPU and stack,
 * MegaROM banks (if applicable), variables and symbols, startup
 * assembly modules, video/audio chips, and the dedicated runtime.
 * Enables and configures support for code generation and conventions
 * specific to the Zilog Z80 CPU, including the definition of the stack
 * size and its starting address. If support for MegaROM expansions is
 * requested, it configures and prepares the corresponding expansion
 * banks. Import and register the following variables into the
 * environment: `A8BANK`, `DOJOERROR`, `DLOADERR`, `DSAVEERR`,
 * `TIMERRUNNING`, `TIMERSTATUS`, `TIMERCOUNTER`, `TIMERINIT`,
 * `TIMERADRESS` (as specified in the documentation),
 * `TILESADDRESS`, `USING`, `COPYOFBITMAPADDRESS`,
 * `COPYOFCOLORMAPADDRESS`, `COPYOFTEXTADDRESS`, `COPYOFTILESADDRESS`,
 * `ISRSVC2`, `BANKSHADOW`, `AY8910TIMER`, `KBDCHAR`, `SCANCODEREAD`,
 * `KEYBOARDPRESSED`, `KEYBOARDACTUAL`, `KEYBOARDELAPSED`,
 * `KEYBOARDASFSTATE`, `KEYBOARDQUEUEWPOS`, `KEYBOARDQUEUERPOS`,
 * `KEYBOARDQUEUE`, `KEYBOARDINKEY`, and `KEYBOARDSHIFT`.
 * Prepare the assembly modules related to the target's startup
 * for deployment. Initialize support for the TMS9918 video chip (video
 * mode, VRAM, colors, and sprites) and the AY8910 sound chip (audio
 * channels, timers/envelopes). If support for the "10-liner" competition
 * is enabled, generate the corresponding runtime and subsequently
 * re-initialize the variables.
 *
 * @param _environment Pointer to the compilation context/environment,
 *          containing the target configuration, stack size and starting
 *          address, support for MegaROM expansions, support for
 *          "10-liners," variable/address tables, assembly modules,
 *          code output buffers, and the general state of the compiler.
 */
void target_initialization(Environment *_environment) {

  int *bankIds = NULL;
  int bankMax = 0;
  int bankCount = 0;

  switch (_environment->ramSize) {
  case 128:
    bankMax = 8; /* 0...15 = 16 banks */
    break;
  case 256:
    bankMax = 16; /* 0...31 = 32 banks */
    break;
  case 512:
    bankMax = 32; /* 0...63 = 64 banks */
    break;
  case 1024:
    bankMax = 64; /* 0...127 = 128 banks */
    break;
  case 2048:
    bankMax = 128; /* 0...255 = 256 banks */
    break;
  case 0:
    bankMax = -1;
    break;
  default:
    CRITICAL_INVALID_RAM_SIZE(_environment->ramSize);
    break;
  }

  if (bankMax > 2) {

    bankIds = malloc(sizeof(int) * (bankMax - 2));

    for (int i = 2; i < bankMax; ++i) {
      bankIds[i - 2] = 4 + bankMax - (i)-1;
      ++bankCount;
    }

    banks_init_extended(_environment, bankIds, bankCount, BANK_SIZE);

    banks_generate(_environment);
  }

  _environment->audioConfig.async = 1;

  variable_import(_environment, "A8BANK", VT_BYTE, 4);
  variable_global(_environment, "A8BANK");

  variable_import(_environment, "DOJOERROR", VT_BYTE, 0);
  variable_global(_environment, "DOJOERROR");

  variable_import(_environment, "DLOADERR", VT_BYTE, 0);
  variable_global(_environment, "DLOADERR");
  variable_import(_environment, "DSAVEERR", VT_BYTE, 0);
  variable_global(_environment, "DSAVEERR");

  variable_import(_environment, "TIMERRUNNING", VT_BYTE, 0);
  variable_global(_environment, "TIMERRUNNING");
  variable_import(_environment, "TIMERSTATUS", VT_BYTE, 0);
  variable_global(_environment, "TIMERSTATUS");
  variable_import(_environment, "TIMERCOUNTER", VT_BUFFER, 16);
  variable_global(_environment, "TIMERCOUNTER");
  variable_import(_environment, "TIMERINIT", VT_BUFFER, 16);
  variable_global(_environment, "TIMERINIT");
  variable_import(_environment, "TIMERADDRESS", VT_BUFFER, 16);
  variable_global(_environment, "TIMERADDRESS");

  variable_import(_environment, "TILESADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "TILESADDRESS");
  variable_import(_environment, "USING", VT_BYTE, 0);

  variable_import(_environment, "COPYOFBITMAPADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COPYOFBITMAPADDRESS");
  variable_import(_environment, "COPYOFCOLORMAPADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COPYOFCOLORMAPADDRESS");
  variable_import(_environment, "COPYOFTEXTADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COPYOFTEXTADDRESS");
  variable_import(_environment, "COPYOFTILESADDRESS", VT_ADDRESS, 0x0000);
  variable_global(_environment, "COPYOFTILESADDRESS");

  variable_import(_environment, "ISRSVC2", VT_BUFFER, 3);
  variable_global(_environment, "ISRSVC2");

  variable_import(_environment, "BANKSHADOW", VT_BYTE, 0);

  variable_import(_environment, "AY8910TIMER", VT_BUFFER, 6);
  variable_global(_environment, "AY8910TIMER");

  variable_import(_environment, "KBDCHAR", VT_BYTE, 0);
  variable_global(_environment, "KBDCHAR");

  variable_import(_environment, "DATAPTR", VT_ADDRESS, 0);
  variable_global(_environment, "DATAPTR");

  variable_import(_environment, "SCANCODEREAD", VT_BUFFER, 16);
  variable_global(_environment, "SCANCODEREAD");

  variable_import(_environment, "KEYBOARDPRESSED", VT_BYTE, 0);
  variable_global(_environment, "KEYBOARDPRESSED");

  variable_import(_environment, "KEYBOARDACTUAL", VT_BYTE, 0xff);
  variable_global(_environment, "KEYBOARDACTUAL");

  variable_import(_environment, "KEYBOARDELAPSED", VT_BYTE, 0);
  variable_global(_environment, "KEYBOARDELAPSED");

  variable_import(_environment, "KEYBOARDASFSTATE", VT_BYTE, 0);
  variable_global(_environment, "KEYBOARDASFSTATE");

  variable_import(_environment, "KEYBOARDQUEUEWPOS", VT_BYTE, 0);
  variable_global(_environment, "KEYBOARDQUEUEWPOS");

  variable_import(_environment, "KEYBOARDQUEUERPOS", VT_BYTE, 0);
  variable_global(_environment, "KEYBOARDQUEUERPOS");

  variable_import(_environment, "KEYBOARDQUEUE", VT_BUFFER, 10);
  variable_global(_environment, "KEYBOARDQUEUE");

  variable_import(_environment, "KEYBOARDINKEY", VT_BYTE, 0xff);
  variable_global(_environment, "KEYBOARDINKEY");

  variable_import(_environment, "KEYBOARDSHIFT", VT_BYTE, 0);
  variable_global(_environment, "KEYBOARDSHIFT");

  for (int i = 0; i < MAX_RESIDENT_SHAREDS; ++i) {
    if (_environment->maxExpansionBankSize[i]) {

      char variableName[MAX_TEMPORARY_STORAGE];

      sprintf(variableName, "BANKWINDOW%2.2x", i);
      variable_import(_environment, variableName, VT_BUFFER,
                      _environment->maxExpansionBankSize[i]);
      variable_global(_environment, variableName);

      sprintf(variableName, "BANKWINDOWID%2.2x", i);
      variable_import(_environment, variableName, VT_WORD, 0xffff);
      variable_global(_environment, variableName);
    }
  }

  outhead0("CODESTART2:");

  outline0("CALL VARINIT2");
  outline0("CALL PROTOTHREADINIT");

  cpu_init(_environment);
  _environment->program.startingAddress = 0x4010;
  _environment->stackSize = 0xf08e - _environment->program.startingAddress;
  _environment->stackStartAddress = 0xf08e;

  deploy_preferred(startup, src_hw_msx1_startup_asm);

  outline0("CALL MSX1STARTUP");

  setup_text_variables(_environment);

  tms9918_initialization(_environment);
  ay8910_initialization(_environment);

  if (_environment->tenLinerRulesEnforced) {
    shell_injection(_environment);
    cpu_call(_environment, "VARINIT");
  }
}

void interleaved_instructions(Environment *_environment) {}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_target_initialization() {

  Environment *environment = test_initialize_environment();
  target_initialization(environment);
  assert(environment->audioConfig.async == 1);
  assert(environment->expansionBanks == NULL);
  assert(environment->program.startingAddress == 0x4010);
  assert(environment->stackSize ==
         0xf08e - environment->program.startingAddress);
  assert(environment->stackStartAddress == 0xf08e);
  assert(variable_find(environment->variables, "A8BANK") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  assert(variable_find(environment->variables, "DLOADERR") != NULL);
  assert(variable_find(environment->variables, "DSAVEERR") != NULL);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "ISRSVC2") != NULL);
  assert(variable_find(environment->variables, "BANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "AY8910TIMER") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "SCANCODEREAD") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDPRESSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDACTUAL") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDELAPSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDASFSTATE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUEWPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUERPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDINKEY") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDSHIFT") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->ramSize = 512;
  target_initialization(environment);
  assert(environment->audioConfig.async == 1);
  assert(environment->expansionBanks != NULL);
  Bank *last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 33);
  assert(environment->program.startingAddress == 0x4010);
  assert(environment->stackSize ==
         0xf08e - environment->program.startingAddress);
  assert(environment->stackStartAddress == 0xf08e);
  assert(variable_find(environment->variables, "A8BANK") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  assert(variable_find(environment->variables, "DLOADERR") != NULL);
  assert(variable_find(environment->variables, "DSAVEERR") != NULL);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "ISRSVC2") != NULL);
  assert(variable_find(environment->variables, "BANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "AY8910TIMER") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "SCANCODEREAD") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDPRESSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDACTUAL") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDELAPSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDASFSTATE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUEWPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUERPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDINKEY") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDSHIFT") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->ramSize = 1024;
  target_initialization(environment);
  assert(environment->audioConfig.async == 1);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 65);
  assert(environment->program.startingAddress == 0x4010);
  assert(environment->stackSize ==
         0xf08e - environment->program.startingAddress);
  assert(environment->stackStartAddress == 0xf08e);
  assert(variable_find(environment->variables, "A8BANK") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  assert(variable_find(environment->variables, "DLOADERR") != NULL);
  assert(variable_find(environment->variables, "DSAVEERR") != NULL);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "ISRSVC2") != NULL);
  assert(variable_find(environment->variables, "BANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "AY8910TIMER") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "SCANCODEREAD") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDPRESSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDACTUAL") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDELAPSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDASFSTATE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUEWPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUERPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDINKEY") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDSHIFT") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->ramSize = 2048;
  target_initialization(environment);
  assert(environment->audioConfig.async == 1);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 129);
  assert(environment->program.startingAddress == 0x4010);
  assert(environment->stackSize ==
         0xf08e - environment->program.startingAddress);
  assert(environment->stackStartAddress == 0xf08e);
  assert(variable_find(environment->variables, "A8BANK") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  assert(variable_find(environment->variables, "DLOADERR") != NULL);
  assert(variable_find(environment->variables, "DSAVEERR") != NULL);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "ISRSVC2") != NULL);
  assert(variable_find(environment->variables, "BANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "AY8910TIMER") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "SCANCODEREAD") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDPRESSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDACTUAL") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDELAPSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDASFSTATE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUEWPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUERPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDINKEY") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDSHIFT") != NULL);
  environment_destroy(environment, 1);

  ////////////////////////////////

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  target_initialization(environment);
  assert(environment->audioConfig.async == 1);
  assert(environment->expansionBanks == NULL);
  assert(environment->program.startingAddress == 0x4010);
  assert(environment->stackSize ==
         0xf08e - environment->program.startingAddress);
  assert(environment->stackStartAddress == 0xf08e);
  assert(variable_find(environment->variables, "A8BANK") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  assert(variable_find(environment->variables, "DLOADERR") != NULL);
  assert(variable_find(environment->variables, "DSAVEERR") != NULL);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "ISRSVC2") != NULL);
  assert(variable_find(environment->variables, "BANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "AY8910TIMER") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "SCANCODEREAD") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDPRESSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDACTUAL") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDELAPSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDASFSTATE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUEWPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUERPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDINKEY") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDSHIFT") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  environment->ramSize = 512;
  target_initialization(environment);
  assert(environment->audioConfig.async == 1);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 33);
  assert(environment->program.startingAddress == 0x4010);
  assert(environment->stackSize ==
         0xf08e - environment->program.startingAddress);
  assert(environment->stackStartAddress == 0xf08e);
  assert(variable_find(environment->variables, "A8BANK") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  assert(variable_find(environment->variables, "DLOADERR") != NULL);
  assert(variable_find(environment->variables, "DSAVEERR") != NULL);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "ISRSVC2") != NULL);
  assert(variable_find(environment->variables, "BANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "AY8910TIMER") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "SCANCODEREAD") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDPRESSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDACTUAL") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDELAPSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDASFSTATE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUEWPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUERPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDINKEY") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDSHIFT") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  environment->ramSize = 1024;
  target_initialization(environment);
  assert(environment->audioConfig.async == 1);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 65);
  assert(environment->program.startingAddress == 0x4010);
  assert(environment->stackSize ==
         0xf08e - environment->program.startingAddress);
  assert(environment->stackStartAddress == 0xf08e);
  assert(variable_find(environment->variables, "A8BANK") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  assert(variable_find(environment->variables, "DLOADERR") != NULL);
  assert(variable_find(environment->variables, "DSAVEERR") != NULL);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "ISRSVC2") != NULL);
  assert(variable_find(environment->variables, "BANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "AY8910TIMER") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "SCANCODEREAD") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDPRESSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDACTUAL") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDELAPSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDASFSTATE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUEWPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUERPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDINKEY") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDSHIFT") != NULL);
  environment_destroy(environment, 1);

  environment = test_initialize_environment();
  environment->tenLinerRulesEnforced = 1;
  variable_define(environment, "SHELL_SOURCE", VT_BUFFER, 0);
  environment->ramSize = 2048;
  target_initialization(environment);
  assert(environment->audioConfig.async == 1);
  assert(environment->expansionBanks != NULL);
  last = environment->expansionBanks;
  while (last->next)
    last = last->next;
  assert(last->id == 129);
  assert(environment->program.startingAddress == 0x4010);
  assert(environment->stackSize ==
         0xf08e - environment->program.startingAddress);
  assert(environment->stackStartAddress == 0xf08e);
  assert(variable_find(environment->variables, "A8BANK") != NULL);
  assert(variable_find(environment->variables, "DOJOERROR") != NULL);
  assert(variable_find(environment->variables, "DLOADERR") != NULL);
  assert(variable_find(environment->variables, "DSAVEERR") != NULL);
  assert(variable_find(environment->variables, "TIMERRUNNING") != NULL);
  assert(variable_find(environment->variables, "TIMERSTATUS") != NULL);
  assert(variable_find(environment->variables, "TIMERCOUNTER") != NULL);
  assert(variable_find(environment->variables, "TIMERINIT") != NULL);
  assert(variable_find(environment->variables, "TIMERADDRESS") != NULL);
  assert(variable_find(environment->variables, "TILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "USING") != NULL);
  assert(variable_find(environment->variables, "COPYOFBITMAPADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFCOLORMAPADDRESS") !=
         NULL);
  assert(variable_find(environment->variables, "COPYOFTEXTADDRESS") != NULL);
  assert(variable_find(environment->variables, "COPYOFTILESADDRESS") != NULL);
  assert(variable_find(environment->variables, "ISRSVC2") != NULL);
  assert(variable_find(environment->variables, "BANKSHADOW") != NULL);
  assert(variable_find(environment->variables, "AY8910TIMER") != NULL);
  assert(variable_find(environment->variables, "KBDCHAR") != NULL);
  assert(variable_find(environment->variables, "DATAPTR") != NULL);
  assert(variable_find(environment->variables, "SCANCODEREAD") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDPRESSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDACTUAL") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDELAPSED") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDASFSTATE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUEWPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUERPOS") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDQUEUE") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDINKEY") != NULL);
  assert(variable_find(environment->variables, "KEYBOARDSHIFT") != NULL);
  environment_destroy(environment, 1);
}

#endif
