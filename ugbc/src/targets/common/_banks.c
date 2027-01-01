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

extern char DATATYPE_AS_STRING[][32];

/**
 * @brief Initialize the memory banks (with default configuration)
 *
 * The purpose of this function is to initialize the memory banks available for
 * the selected target (such as a home computer or console) by configuring their
 * number, size, and initial state according to the architecture's default
 * values. It does not return a direct value; the outcome and any created
 * structures are recorded within the compilation context.
 *
 * @param _environment Pointer to the current compilation environment. It
 * contains metadata about the target (CPU, memory map, hardware constraints),
 * active options, and the tables/lists used to track memory banks during code
 * generation.
 */
void banks_init(Environment *_environment) {

  _environment->expansionBanks = NULL;

  for (int i = 0; i < BANK_COUNT; ++i) {
    Bank *bank = malloc(sizeof(Bank));
    bank->address = 0x0;
    bank->filename = NULL;
    bank->id = i;
    char bankName[MAX_TEMPORARY_STORAGE];
    sprintf(bankName, "BANK%2.2x", i);
    bank->name = strdup(bankName);
    bank->remains = BANK_SIZE;
    bank->space = BANK_SIZE;
    bank->baseAddress = BANK_BASE_ADDRESS;
    bank->next = _environment->expansionBanks;
    bank->data = malloc(BANK_SIZE);
    bank->defaultResident = 1;
    memset(bank->data, 0, BANK_SIZE);
    _environment->expansionBanks = bank;
    _environment->maxExpansionBankSize[i] = 0;
  }
}

/**
 * @brief Initialize the memory banks (with custom configuration)
 *
 * The purpose of this function is to initialize the memory banks available for
 * the selected target (such as a home computer or console) by configuring their
 * number, size, and initial state according to the given parameters. It does
 * not return a direct value; the outcome and any created structures are
 * recorded within the compilation context.
 *
 * @param _environment Pointer to the current compilation environment. It
 * contains metadata about the target (CPU, memory map, hardware constraints),
 * active options, and the tables/lists used to track memory banks during code
 * generation.
 *
 * @param _allowed Array of bank's ids
 * @param _allowed_count Number of banks to initialize
 * @param _allowed_size Size of each bank to inizialize
 */
void banks_init_extended(Environment *_environment, int *_allowed,
                         int _allowed_count, int _allowed_size) {

  _environment->expansionBanks = NULL;

  if (_allowed != NULL && _allowed_size > 0) {
    for (int i = 0; i < _allowed_count; ++i) {
      Bank *bank = malloc(sizeof(Bank));
      bank->address = 0x0;
      bank->filename = NULL;
      bank->id = _allowed[i];
      char bankName[MAX_TEMPORARY_STORAGE];
      sprintf(bankName, "BANK%2.2x", _allowed[i]);
      bank->name = strdup(bankName);
      bank->remains = _allowed_size;
      bank->space = _allowed_size;
      bank->baseAddress = BANK_BASE_ADDRESS;
      bank->next = _environment->expansionBanks;
      bank->data = malloc(_allowed_size);
      bank->defaultResident = 1;
      memset(bank->data, 0, _allowed_size);
      _environment->expansionBanks = bank;
      _environment->maxExpansionBankSize[i + 1] = 0;
    }
  }
}

/**
 * @brief Checks whether at least one memory expansion bank has been used
 *
 * This function checks whether at least one memory expansion bank in the
 * specified environment has been used to store the contents of a variable
 * (via `banks_store`) or a block of data (via `banks_store_data`).
 * This function is used for a quick check performed before emitting
 * code, allocating resources, or executing finalization steps related to
 * memory banks.
 *
 * @param _environment Pointer to the current compilation environment. It
 * contains metadata about the target (CPU, memory map, hardware constraints),
 * active options, and the tables/lists used to track memory banks during code
 * generation.
 * @return int Value `1` if at least one expansion bank is occupied/in use by
 *      a variable or a block of memory; a value of `0` if no expansion banks
 *      have been used.
 */
int banks_any_used(Environment *_environment) {

  Bank *bank = _environment->expansionBanks;
  while (bank) {
    if (bank->name && (bank->space != bank->remains)) {
      return 1;
    }
    bank = bank->next;
  }

  return 0;
}

/**
 * @brief Retrieve the default exchange memory area for bank memory
 *
 * This function retrieves the identifier of the default swap area
 * associated with a specific expanded memory bank (`_bank`) within
 * the execution context.
 *
 * @param _environment Pointer to the compilation context/environment
 *    that maintains the global state, the bank table, and hardware
 *    configurations.
 * @param _bank The index or identifier of the expanded memory bank
 *    to be queried.
 * @return int The value of the default swap area for the requested
 *    bank.
 */
int banks_get_default_resident(Environment *_environment, int _bank) {

  Bank *bank = _environment->expansionBanks;
  while (bank) {
    if (bank->id == _bank) {
      return bank->defaultResident;
    }
    bank = bank->next;
  }

  return 1;
}

/**
 * @brief Returns the actual name (assembly symbol) of starting address of a
 * memory bank
 *
 * Returns the actual name (assembly symbol) associated with the starting
 * address of the memory bank identified by `_bank`. If an absolute memory
 * address was defined during initialization, that value/symbol is returned;
 * otherwise, the bank's name is used as the starting symbol for the bank
 * itself. The presence or actual definition of the symbol depends on whether
 * the target supports memory bank management. `_bank` must fall within the
 * range of available banks; invalid values ​​result in a compilation error.
 *
 * @param _environment Pointer to the compilation/target environment.
 * @param _bank The index of the memory bank interested
 * @return char* Actual name (assembly symbol) of starting address.
 */
char *banks_get_address(Environment *_environment, int _bank) {

  Variable *bankAddress =
      variable_temporary(_environment, VT_ADDRESS, "(address)");

  if (banks_any_used(_environment)) {

    Bank *bank = _environment->expansionBanks;

    while (bank) {
      if (bank->id == _bank) {
        break;
      }
      bank = bank->next;
    }

    if (!bank) {
      CRITICAL_OUT_OF_BANKS();
    }

    if (bank->bankAddress) {
      variable_store(_environment, bankAddress->name, bank->bankAddress);
    } else {
      cpu_addressof_16bit(_environment, bank->name, bankAddress->realName);
    }
  }

  return bankAddress->realName;
}

/**
 * @brief Returns a variable with the starting address of a bank.
 *
 * Returns the variable associated with the starting
 * address of the memory bank contained in variable `_bank`.
 * The calculation is performed dynamically, using a compiled jump table.
 *
 * @param _environment Pointer to the compilation/target environment.
 * @param _bank The index of the memory bank interested
 * @return char* Variable with starting address.
 */
Variable *banks_get_address_var(Environment *_environment, char *_bank) {

  Variable *bankAddress =
      variable_temporary(_environment, VT_ADDRESS, "(address)");

  if (banks_any_used(_environment)) {

    Variable *bank =
        variable_retrieve_or_define(_environment, _bank, VT_WORD, 0);

    cpu_address_table_call(_environment, "EXPBANKS", bank->realName,
                           bankAddress->realName);

    return bankAddress;

  } else {
    return bankAddress;
  }
}

int banks_store_standard(Environment *_environment, Variable *_variable,
                         int _resident) {

  Bank *bank = _environment->expansionBanks;

  while (bank) {
    if (bank->remains > _variable->size) {
      break;
    }
    bank = bank->next;
  }

  if (!bank) {
    return 0;
  }

  memory_area_unassign(_environment->memoryAreas, _variable);

  _variable->bankAssigned = bank->id;
  _variable->absoluteAddress = bank->baseAddress + bank->address;
  _variable->residentAssigned = _resident;
  _variable->variableUniqueId = UNIQUE_RESOURCE_ID;
  _variable->bankReadOrWrite = 1;

  if (_variable->valueBuffer) {
    memcpy(&bank->data[bank->address], _variable->valueBuffer, _variable->size);
  } else {
    if (_variable->value) {
      if (_variable->type == VT_TARRAY) {
        switch (VT_BITWIDTH(_variable->arrayType)) {
        case 32: {
          for (int i = 0; i < (_variable->size); i += 4) {
#ifdef CPU_BIG_ENDIAN
            bank->data[bank->address + i] = ((_variable->value >> 24) & 0xff);
            bank->data[bank->address + i + 1] =
                ((_variable->value >> 16) & 0xff);
            bank->data[bank->address + i + 2] =
                ((_variable->value >> 8) & 0xff);
            bank->data[bank->address + i + 3] = (_variable->value & 0xff);
#else
            bank->data[bank->address + i + 3] =
                ((_variable->value >> 24) & 0xff);
            bank->data[bank->address + i + 2] =
                ((_variable->value >> 16) & 0xff);
            bank->data[bank->address + i + 1] =
                ((_variable->value >> 8) & 0xff);
            bank->data[bank->address + i] = (_variable->value & 0xff);
#endif
          }
          break;
        }
        case 16: {
          for (int i = 0; i < (_variable->size); i += 2) {
#ifdef CPU_BIG_ENDIAN
            bank->data[bank->address + i] = ((_variable->value >> 8) & 0xff);
            bank->data[bank->address + i + 1] = (_variable->value & 0xff);
#else
            bank->data[bank->address + i] = (_variable->value & 0xff);
            bank->data[bank->address + i + 1] =
                ((_variable->value >> 8) & 0xff);
#endif
          }
          break;
        }
        case 8:
          memset(&bank->data[bank->address], (_variable->value & 0xff),
                 _variable->size);
          break;
        case 1:
          memset(&bank->data[bank->address], (_variable->value ? 0xff : 0x00),
                 _variable->size);
          break;
        case 0:
          CRITICAL_DATATYPE_UNSUPPORTED(
              "BANKED", DATATYPE_AS_STRING[_variable->arrayType]);
        }
      } else {
        switch (VT_BITWIDTH(_variable->type)) {
        case 32: {
          for (int i = 0; i < (_variable->size); i += 4) {
#ifdef CPU_BIG_ENDIAN
            bank->data[bank->address + i] = ((_variable->value >> 24) & 0xff);
            bank->data[bank->address + i + 1] =
                ((_variable->value >> 16) & 0xff);
            bank->data[bank->address + i + 2] =
                ((_variable->value >> 8) & 0xff);
            bank->data[bank->address + i + 3] = (_variable->value & 0xff);
#else
            bank->data[bank->address + i + 3] =
                ((_variable->value >> 24) & 0xff);
            bank->data[bank->address + i + 2] =
                ((_variable->value >> 16) & 0xff);
            bank->data[bank->address + i + 1] =
                ((_variable->value >> 8) & 0xff);
            bank->data[bank->address + i] = (_variable->value & 0xff);
#endif
          }
          break;
        }
        case 16: {
          for (int i = 0; i < (_variable->size); i += 2) {
#ifdef CPU_BIG_ENDIAN
            bank->data[bank->address + i] = (_variable->value & 0xff);
            bank->data[bank->address + i + 1] =
                ((_variable->value >> 8) & 0xff);
#else
            bank->data[bank->address + i + 1] =
                ((_variable->value >> 8) & 0xff);
            bank->data[bank->address + i] = (_variable->value & 0xff);
#endif
          }
          break;
        }
        case 8:
          memset(&bank->data[bank->address], (_variable->value & 0xff),
                 _variable->size);
          break;
        case 1:
          memset(&bank->data[bank->address], (_variable->value ? 0xff : 0x00),
                 _variable->size);
          break;
        case 0:
          CRITICAL_DATATYPE_UNSUPPORTED("BANKED",
                                        DATATYPE_AS_STRING[_variable->type]);
        }
      }
    } else {
      memset(&bank->data[bank->address], 0, _variable->size);
    }
  }

  bank->address += _variable->size;
  bank->remains -= _variable->size;

  // Now we must calculate the effective size occupied by
  // memory block, when it will be uncompressed. It is needed
  // to have enough memory into the resident part of the
  // memory. If uncompressed size is zero, it means that
  // the memory block is not compressed -- so we can use the
  // size as well.

  if (_variable->uncompressedSize) {
#if defined(__coco3__) || defined(__coco3b__)
    if (_variable->type != VT_IMAGE && _variable->type != VT_SAMPLES) {
#endif
#if defined(__pc128op__)
      if (_variable->type != VT_SAMPLES) {
#endif
        if (_environment->maxExpansionBankSize[_resident] <
            _variable->uncompressedSize) {
          _environment->maxExpansionBankSize[_resident] =
              _variable->uncompressedSize;
        }
#if (defined(__pc128op__))
      }
#endif
#if (defined(__coco3__) || defined(__coco3b__))
    }
#endif
  } else if (_variable->frameSize) {
    if (_environment->maxExpansionBankSize[_resident] < _variable->frameSize) {
      _environment->maxExpansionBankSize[_resident] = _variable->frameSize;
    }
  } else {
    if (_environment->maxExpansionBankSize[_resident] < _variable->size) {
      _environment->maxExpansionBankSize[_resident] = _variable->size;
    }
  }

  return 1;
}

int banks_store_contiguos(Environment *_environment, Variable *_variable,
                          int _resident) {

  Bank *previousBank = _environment->expansionBanks;
  Bank *bank = previousBank->next;
  Bank *firstBank = NULL;

  int spaceNeeded = _variable->size;
  while (previousBank && bank) {
    if (previousBank->remains > 0 && bank->remains == bank->space) {
      if (!firstBank) {
        firstBank = previousBank;
      }
      spaceNeeded -= bank->space;
      if (spaceNeeded <= 0) {
        break;
      }
    }
    previousBank = bank;
    bank = bank->next;
  }

  if (!firstBank) {
    return 0;
  }

  memory_area_unassign(_environment->memoryAreas, _variable);

  _variable->bankAssigned = firstBank->id;
  _variable->absoluteAddress = firstBank->baseAddress + firstBank->address;
  _variable->residentAssigned = _resident;
  _variable->variableUniqueId = UNIQUE_RESOURCE_ID;
  _variable->bankReadOrWrite = 1;

  spaceNeeded = _variable->size;
  if (_variable->valueBuffer) {
    Bank *bank = firstBank;
    int offset = 0;
    while (spaceNeeded > 0) {
      int remainSize = bank->remains;
      if (spaceNeeded < bank->remains) {
        remainSize = spaceNeeded;
      }
      memcpy(&bank->data[bank->address], _variable->valueBuffer + offset,
             remainSize);
      offset += remainSize;
      spaceNeeded -= remainSize;
      bank->address += remainSize;
      bank->remains = 0;
      bank = bank->next;
      if (!bank) {
        return 0;
      }
    }
  } else {
    Bank *bank = firstBank;
    int offset = 0;
    while (spaceNeeded > 0) {
      int remainSize = bank->remains;
      if (spaceNeeded < bank->remains) {
        remainSize = spaceNeeded;
      }
      memset(&bank->data[bank->address], 0, remainSize);
      offset += remainSize;
      spaceNeeded -= remainSize;
      bank->address += remainSize;
      bank->remains = 0;
      bank = bank->next;
      if (!bank) {
        return 0;
      }
    }
  }

  return 1;
}

/**
 * @brief Assigns the content of a variable to one or more memory expansion
 * banks
 *
 * This function assigns the content of a variable (`_variable`) to one or more
 * memory expansion banks within a given compilation/execution context
 * (`_environment`), while managing any associated resident swap memory
 * (`_resident`) and potential contiguous allocation (`_contiguos`). In standard
 * mode, the data is placed into the selected expansion bank; when `_contiguos
 * == 1`, the data is distributed across multiple adjacent banks. Allocation
 * across contiguous banks is only effectively usable if the routines that will
 * read or process that data support multi-bank access.
 *
 * @param _environment Pointer to the current compilation environment. It
 *    contains metadata about the target (CPU, memory map, hardware
 *    constraints), active options, and the tables/lists used to track memory
 *    banks during code generation.
 * @param _variable The variable whose content is to be stored in the expansion
 *    banks.
 * @param _resident Indicates any resident swap memory associated with the
 *    operation.
 * @param _contiguos If set to `1`, it requests that the content be distributed
 *    across
 * @return int 0 if no memory bank is available, 1 otherwise.
 */
int banks_store(Environment *_environment, Variable *_variable, int _resident,
                int _contiguos) {

  if (_contiguos) {
    return banks_store_contiguos(_environment, _variable, _resident);
  } else {
    return banks_store_standard(_environment, _variable, _resident);
  }
}

////////////////////////////////////////////////////////////////////////////////////

/**
 * @brief Assigns a block of raw data—identified to an expansion memory bank
 *
 * This function assigns a block of raw data—identified by the pointer `_data`
 * and the length `_size`—to a specific memory expansion bank within the
 * compilation/execution context. It does not operate on an already-typed
 * `Variable` structure, nor does it handle parameters for resident swap
 * memory (`_resident`) or contiguous allocation (`_contiguous`); instead,
 * it directly stores a buffer of bytes. `_data` must not remain valid for
 * the entire duration of the operation, since it will be copied, and `_size`
 * must accurately reflect the actual length of the block to prevent
 * out-of-memory conditions.
 *
 * @param _environment Pointer to the current compilation environment. It
 *    contains metadata about the target (CPU, memory map, hardware
 *    constraints), active options, and the tables/lists used to track memory
 *    banks during code generation.
 * @param _data Pointer to the beginning of the data block to be stored.
 * @param _size The size of the data block (in bytes, following the project's
 *    convention).
 * @return int The id of the bank used.
 */
int banks_store_data(Environment *_environment, char *_data, int _size) {

  Bank *bank = _environment->expansionBanks;

  while (bank) {
    if (bank->remains == bank->space) {
      break;
    }
    bank = bank->next;
  }

  if (!bank) {
    return -1;
  }

  memcpy(&bank->data[0], _data, _size);

  bank->address += _size;
  bank->remains -= _size;

  return bank->id;
}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_banks_init() {

  {
    Environment *environment = test_initialize_environment();
    assert(environment->expansionBanks == NULL);
    environment_destroy(environment, 1);
  }

  {
    Environment *environment = test_initialize_environment();
    char *expected = calloc(BANK_SIZE, 1);
    banks_init(environment);
    if ((BANK_COUNT > 0) && (BANK_SIZE > 0)) {
      assert(environment->expansionBanks != NULL);
      Bank *first = environment->expansionBanks;
      int count = 0;
      while (first) {
        // char bankName[MAX_TEMPORARY_STORAGE];
        // sprintf(bankName, "BANK%2.2x", BANK_COUNT - count - 1);
        assert(first->address == 0);
        assert(first->filename == NULL);
        // assert(first->id == count);
        // assert(strcmp(first->name, bankName) == 0);
        assert(first->remains == BANK_SIZE);
        assert(first->baseAddress == BANK_BASE_ADDRESS);
        assert(first->data != NULL);
        assert(memcmp(first->data, expected, BANK_SIZE) == 0);
        assert(first->defaultResident == 1);
        assert(environment->maxExpansionBankSize[first->id] == 0);
        ++count;
        first = first->next;
      }
      assert(count == BANK_COUNT);
    } else {
      assert(environment->expansionBanks == NULL);
    }
    environment_destroy(environment, 1);
  }
}

int test_banks_init_extended() {

  {
    Environment *environment = test_initialize_environment();
    assert(environment->expansionBanks == NULL);
    environment_destroy(environment, 1);
  }

  {
    Environment *environment = test_initialize_environment();
    char *expected = calloc(1024, 1);
    banks_init_extended(environment, NULL, 0, 0);
    assert(environment->expansionBanks == NULL);
    int allowed[1] = {42};
    banks_init_extended(environment, &allowed[0], 0, 0);
    assert(environment->expansionBanks == NULL);
    banks_init_extended(environment, &allowed[0], 1, 0);
    assert(environment->expansionBanks == NULL);
    banks_init_extended(environment, &allowed[0], 1, 1024);
    assert(environment->expansionBanks != NULL);
    Bank *first = environment->expansionBanks;
    int count = 0;
    while (first) {
      // char bankName[MAX_TEMPORARY_STORAGE];
      // sprintf(bankName, "BANK%2.2x", BANK_COUNT - count - 1);
      assert(first->address == 0);
      assert(first->filename == NULL);
      // assert(first->id == count);
      // assert(strcmp(first->name, bankName) == 0);
      assert(first->remains == 1024);
      assert(first->baseAddress == BANK_BASE_ADDRESS);
      assert(first->data != NULL);
      assert(memcmp(first->data, expected, 1024) == 0);
      assert(first->defaultResident == 1);
      assert(environment->maxExpansionBankSize[first->id] == 0);
      ++count;
      first = first->next;
    }
    assert(count == 1);
    environment_destroy(environment, 1);
  }
}

int test_banks_get_address() {

  {
    Environment *environment = test_initialize_environment();
    assert(environment->expansionBanks == NULL);
    environment_destroy(environment, 1);
  }

  if (BANK_COUNT > 0) {
    {
      Environment *environment = test_initialize_environment();
      banks_init(environment);
      char *expected = strdup(environment->expansionBanks->name);
      assert(environment->expansionBanks != NULL);
      assert(strstr(banks_get_address(environment, 0), "_") != NULL);
    }
  }
}

int test_banks_get_address_var() {

  {
    Environment *environment = test_initialize_environment();
    assert(environment->expansionBanks == NULL);
    environment_destroy(environment, 1);
  }

  if (BANK_COUNT > 0) {
    {
      Environment *environment = test_initialize_environment();
      Variable *banco = variable_define(environment, "banco", VT_BYTE, 0);
      banks_init(environment);
      char *expected = strdup(environment->expansionBanks->name);
      assert(environment->expansionBanks != NULL);
      assert(banks_get_address_var(environment, banco->name) != NULL);
    }
  }
}

int test_banks_store() {

  {
    Environment *environment = test_initialize_environment();
    assert(environment->expansionBanks == NULL);
    environment_destroy(environment, 1);
  }

  if (BANK_COUNT > 0) {
    {
      Environment *environment = test_initialize_environment();
      banks_init(environment);
      Variable *variabile =
          variable_define(environment, "variabile", VT_WORD, 0);
      char *expected = strdup(environment->expansionBanks->name);
      assert(environment->expansionBanks != NULL);
      assert(banks_store(environment, variabile, 0, 0) == 1);
    }
  }
}

int test_banks_store_data() {

  {
    Environment *environment = test_initialize_environment();
    assert(environment->expansionBanks == NULL);
    environment_destroy(environment, 1);
  }

  if (BANK_COUNT > 0) {
    {
      Environment *environment = test_initialize_environment();
      banks_init(environment);
      char *memory = malloc(128);
      char *expected = strdup(environment->expansionBanks->name);
      assert(environment->expansionBanks != NULL);
      assert(banks_store_data(environment, memory, 128) ==
             environment->expansionBanks->id);
    }
  }
}

int test_banks_any_used() {

  {
    Environment *environment = test_initialize_environment();
    assert(environment->expansionBanks == NULL);
    environment_destroy(environment, 1);
  }

  if (BANK_COUNT > 0) {
    {
      Environment *environment = test_initialize_environment();
      banks_init(environment);
      char *memory = malloc(128);
      assert(environment->expansionBanks != NULL);
      assert(banks_any_used(environment) == 0);
      assert(banks_store_data(environment, memory, 128) ==
             environment->expansionBanks->id);
      assert(banks_any_used(environment) == 1);
    }
  }
}

int test_banks_get_default_resident() {

  {
    Environment *environment = test_initialize_environment();
    assert(environment->expansionBanks == NULL);
    environment_destroy(environment, 1);
  }

  if (BANK_COUNT > 0) {
    {
      Environment *environment = test_initialize_environment();
      banks_init(environment);
      assert(environment->expansionBanks != NULL);
      assert(banks_get_default_resident(environment,
                                        environment->expansionBanks->id) ==
             environment->expansionBanks->defaultResident);
    }
  }
}

int suite_banks() {

  // banks_init
  test_banks_init();

  // banks_init
  test_banks_init_extended();

  // banks_get_address
  test_banks_get_address();

  // banks_get_address_var
  test_banks_get_address_var();

  // banks_store
  test_banks_store();

  // banks_store_data
  test_banks_store_data();

  // banks_any_used
  test_banks_any_used();

  // banks_get_default_resident
  test_banks_get_default_resident();
}

#endif