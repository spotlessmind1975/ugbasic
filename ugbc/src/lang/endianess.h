#ifndef __UGBASICENDIANESS__
#define __UGBASICENDIANESS__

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

#ifdef CPU_BIG_ENDIAN
    #define ENDIANESSVALUE 1    /* big endian */
    #define IMAGE_GET_WIDTH( buffer, offset, width ) \
        if ( IMAGE_WIDTH_SIZE == 1 ) { \
            width = buffer[offset+IMAGE_WIDTH_OFFSET]; \
        } else { \
            width = 256*buffer[offset+IMAGE_WIDTH_OFFSET] + buffer[offset+IMAGE_WIDTH_OFFSET+1]; \
        }
    #define IMAGE_GET_HEIGHT( buffer, offset, height ) \
        if ( IMAGE_HEIGHT_SIZE == 1 ) { \
            height = buffer[offset+IMAGE_HEIGHT_OFFSET]; \
        } else { \
            height = 256*buffer[offset+IMAGE_HEIGHT_OFFSET] + buffer[offset+IMAGE_HEIGHT_OFFSET+1]; \
        }
#else
    #define ENDIANESSVALUE 0    /* little endian */
    #define IMAGE_GET_WIDTH( buffer, offset, width ) \
        if ( IMAGE_WIDTH_SIZE == 1 ) { \
            width = buffer[offset+IMAGE_WIDTH_OFFSET]; \
        } else { \
            width = buffer[offset+IMAGE_WIDTH_OFFSET] + 256 * buffer[offset+IMAGE_WIDTH_OFFSET+1]; \
        }
    #define IMAGE_GET_HEIGHT( buffer, offset, height ) \
        if ( IMAGE_HEIGHT_SIZE == 1 ) { \
            height = buffer[offset+IMAGE_HEIGHT_OFFSET]; \
        } else { \
            height = buffer[offset+IMAGE_HEIGHT_OFFSET] + 256 * buffer[offset+IMAGE_HEIGHT_OFFSET+1]; \
        }
#endif

#endif