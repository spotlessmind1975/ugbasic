#ifndef __UGBASICPROTOTYPES__
#define __UGBASICPROTOTYPES__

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

extern int yyposno;

void show_usage_and_exit( int _argc, char *_argv[] );
int assembly_line_is_a_comment( const char * _line );

const char* strstrcase( const char* _haystack, const char* _needle );
const char *strrstr(const char *haystack, const char *needle);
char * strreplace( const char * _orig, const char * _rep, const char * _with);



int embedparse (void *);
int embed_scan_string (const char *);
char * strtoupper( char * _string );
char * basename( char * _path );
char * strcopy( char * _dest, char * _source );
char * import_file_name( char * _import_path );
int pattern_match( char * _pattern, char * _value );


#endif