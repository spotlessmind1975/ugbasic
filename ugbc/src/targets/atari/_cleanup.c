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

void target_prepare_finalization( Environment * _environment ) {

}

void target_finalization( Environment * _environment ) {

    gtia_finalization( _environment );
    pokey_finalization( _environment );

    deploy( vars2, src_hw_atari_vars2_asm);

    outhead0(".segment \"CODE\"");
    outhead0("MAINEND:");
    outhead0(".endproc");

    MemoryArea * actual = _environment->memoryAreas;
    while( actual ) {
        if ( actual->type == MAT_DIRECT ) {
            outhead1(".SEGMENT \"LHDR%3.3x\"", actual->id );
            outhead1(".word   $%4.4x", actual->start );
            outhead1(".word   $%4.4x", actual->end - actual->start );
        }
        actual = actual->next;
    }

    outhead0(".SEGMENT \"EXEHDR\"");
    outhead0(".word   $FFFF");
    outhead0(".word   MAINENTRY");
    outhead0(".word   MAINENTRY::MAINEND - 1");

    outhead0(".segment \"AUTOSTRT\"");
    outhead0(".word   $02E0");
    outhead0(".word   $02E1");
    outhead0(".word   MAINENTRY");

}

void target_analysis( Environment * _environment ) {
    
}