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

typedef struct _Environment Environment;

int yylinenoget ( );

int yyerror( Environment * _ignored, const char * _message );
int yywarning( Environment * _ignored, const char * _message );

int assemblyLineIsAComment( char * _buffer );
const char* strstrcase( const char* _x, const char* _y );
const char *strrstr(const char *haystack, const char *needle);
char * strreplace( const char * _orig, const char * _rep, const char * _with);

int buffered_fputs( Environment * _environment, const char * _string, FILE * _stream);
void buffered_fprintf( Environment * _environment, FILE * _stream, const char * _format, ...);
size_t buffered_fwrite( Environment * _environment, void * _data, size_t _size, size_t _count, FILE * _stream);
void buffered_push_output( Environment * _environment );
void buffered_output( Environment * _environment, FILE * _stream );
void buffered_prepend_output( Environment * _environment );
void buffered_pop_output( Environment * _environment );
int embedparse (void *);
int embed_scan_string (const char *);
char * strtoupper( char * _string );
char * basename( char * _path );
char * strcopy( char * _dest, char * _source );
char * import_file_name( char * _import_path );
int pattern_match( char * _pattern, char * _value );


#endif