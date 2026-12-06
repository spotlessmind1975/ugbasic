#ifndef __UGBASICSYMBOLS__
#define __UGBASICSYMBOLS__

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
 * @brief Type of dialects
 *
 * Select the language variant of ugBASIC that governs the semantics of 
 * keywords and syntactic constructs. This determines the active dialect 
 * for ugBASIC, controlling the semantic behavior of keywords and the rules 
 * for syntax parsing.
 */

typedef enum _Dialect {

    /** 
     *  ugBASIC language (default) (<b>UGBASIC</b>)
     */
    DI_UGBASIC = 0,

    /** 
     *  Tuned Simons' BASIC  (<b>TSB</b>)
     */
    DI_TSB = 1,

    /** 
     *  Atari (8 bit) BASIC (<b>ATARI</b>, <b>ATARI BASIC</b>)
     */
    DI_ATARI_BASIC = 2,

    /** 
     *  Extended Color BASIC (<b>EXTENDED COLOR BASIC</b>)
     */
    DI_ECB = 3,

    /** 
     *  Thomson BASIC (<b>THOMSON BASIC</b>)
     */
    DI_THOMSON = 4

} Dialect;

#endif
