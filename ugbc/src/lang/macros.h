#ifndef __UGBASICMACROS__
#define __UGBASICMACROS__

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

#ifdef _DEBUG

    /**
    * @brief Tracing macro (with a message and no parameter)
    *
    * This macro implements primitive call tracing during the execution 
    * of compilation, recording entry into or passage through functions to 
    * track the execution flow in a simple, lightweight manner. When the program 
    * is not compiled in "DEBUG" mode, the macro expands into an empty statement 
    * (a no-op), ensuring there is no impact on performance or the size of the 
    * final binary.
    */

    #define TRACE0( s )         \
                                (void)printf( "trace: %s\n", s );

    /**
    * @brief Tracing macro (with a message and one parameter)
    *
    * This macro implements primitive call tracing during the execution 
    * of compilation, recording entry into or passage through functions to 
    * track the execution flow in a simple, lightweight manner. When the program 
    * is not compiled in "DEBUG" mode, the macro expands into an empty statement 
    * (a no-op), ensuring there is no impact on performance or the size of the 
    * final binary.
    */

    #define TRACE1( s, p1 )     \
                                { \
                                    char temporary[MAX_TEMPORARY_STORAGE]; \
                                    (void)sprintf( temporary, s, p1 ); \
                                    TRACE0( temporary ); \
                                }

    /**
    * @brief Tracing macro (with a message a two parameters)
    *
    * This macro implements primitive call tracing during the execution 
    * of compilation, recording entry into or passage through functions to 
    * track the execution flow in a simple, lightweight manner. When the program 
    * is not compiled in "DEBUG" mode, the macro expands into an empty statement 
    * (a no-op), ensuring there is no impact on performance or the size of the 
    * final binary.
    */

    #define TRACE2( s, p1, p2 ) \
                                { \
                                    char temporary[MAX_TEMPORARY_STORAGE]; \
                                    (void)sprintf( temporary, s, p1, p2 ); \
                                    TRACE0( temporary ); \
                                }
#else
    #define TRACE0( s )             (void) s;
    #define TRACE1( s, p1 )         (void) s; (void) p1;
    #define TRACE2( s, p1, p2 )     (void) s; (void) p1; (void) p2;
#endif

#endif
