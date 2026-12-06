#ifndef __UGBASICSTRUCTURES__
#define __UGBASICSTRUCTURES__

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

/**
 * @brief Structure of a single bank
 *
 * This data structure models a single memory bank, managed by the compiler during 
 * the code/data generation and allocation phase for the target platform. Through 
 * the `next` pointer, these banks are organized into a singly linked list, allowing 
 * the system to traverse, inventory, and sequentially allocate available memory regions.
 * This structure enables ugBASIC to precisely track the occupancy of each bank without 
 * relying on a single, fixed layout; it manages both directly addressable banks and 
 * expanded or switched banks—accessed via memory windows—within a single, unified model.
 */

typedef struct _Bank {

    /** 
     * Unique identification of the bank (mostly sequential)
     */
    int id;

    /** 
     * The name serves as a symbolic identifier for the bank.
     **/
    char * name;

    /** 
     * The starting address of the memory bank.
     **/
    int address;

    /** 
     * An optional filename allows the bank to be linked to an external 
     * file—such as a binary file or an asset—that is loaded or 
     * generated specifically for that bank. */
    char *filename;

    /** 
     * Capacity of the bank (in bytes)
     **/
    int space;

    /** 
     * Remaining size (in bytes) 
     */
    int remains;

    /** 
     * The offset within the resident RAM indicates where the bank (or its image) 
     * is located relative to the compiler's resident RAM buffer or space. */
    int baseAddress;

    /** 
     *  This field contains the actual buffer of bytes written to the bank. */
    char * data;

    /** 
     * This is an internal offset used to reference or advance within the 
     * already populated content. */
    int bankAddress;

    /**
     * A pointer to an associated resident memory block links the bank to a 
     * staging area in resident RAM. This is used when the bank is not directly
     * accessible or cannot be mapped in its entirety as a single view, serving 
     * as a transit or copy buffer.
     */
    int defaultResident;

    /** 
     * Link to the next bank (NULL if this is the last one) 
     */
    struct _Bank * next;

} Bank;

#endif
