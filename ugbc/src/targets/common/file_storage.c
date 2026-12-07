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

/**
 * @brief Emit code for <strong>FILE ... AS ...</strong>
 * 
 * @param _environment Current calling environment
 * @param _name Name of the storage
 */
/* <usermanual>
@keyword FILE (storage)

@english

Inside a ''BEGIN STORAGE...END STORAGE'' block, the ''FILE'' command plays 
a crucial role in the process of embedding external data directly into the 
storage medium you are defining while compiling your program. Imagine you 
want to include a set of configuration data or any other static file 
directly into your program's storage medium, the ''FILE'' command allows 
you to do just that.

The basic syntax is to indicate the name of the source file that will be 
inserted into the media. If you do not want to use the same name, you can 
indicate an alias (''AS target'').

The addition of the ''CSV OF type'' statement is a powerful feature that 
allows you to include Comma Separated Values (CSV) files and specify the 
data type of each column. Instead of treating the CSV file as a simple 
block of bytes (as the ''FILE'' statement alone would), the compiler will 
parse the contents of the CSV file and convert it into a more structured 
internal representation that is ready for use by your program. The kind
of structure will be described by the datatype ''type''.

@italian
All'interno di un blocco ''BEGIN STORAGE...END STORAGE'', il comando 
''FILE'' svolge un ruolo cruciale nel processo di inserimento di dati 
esterni direttamente nel supporto di memorizzazione che si sta definendo 
durante la compilazione del programma. Immaginate di voler includere un set
di dati di configurazione o qualsiasi altro file statico direttamente nel 
supporto di memorizzazione del programma: il comando ''FILE'' vi permette 
di fare proprio questo.

La sintassi di base consiste nell'indicare il nome del file sorgente che 
verrà inserito nel supporto. Se non si desidera utilizzare lo stesso nome, 
è possibile indicare un alias (''AS target'').

L'aggiunta dell'istruzione ''CSV OF type'' è una potente funzionalità che 
consente di includere file con valori separati da virgola (CSV) e di 
specificare il tipo di dati di ciascuna colonna. Invece di trattare il 
file CSV come un semplice blocco di byte (come farebbe la sola istruzione 
''FILE''), il compilatore analizzerà il contenuto del file CSV e lo 
convertirà in una rappresentazione interna più strutturata, pronta per l'uso 
da parte del programma. Il tipo di struttura sarà descritto dal tipo 
di dati ''type''.

@syntax FILE source [AS target] [CSV OF type]

@example FILE "examples/data.dat"
@example FILE "sprites.png" AS "sprites.dat"
@example FILE "examples/data.csv" CSV OF BYTE
@example BEGIN TYPE point
@example     x AS POSITION
@example     x AS POSITION
@example END TYPE point
@example FILE "examples/structure.csv" CSV OF point

@usedInExample storage_example_01.bas

@seeAlso BEGIN STORAGE
@target all
</usermanual> */
void file_storage( Environment * _environment, char * _source_name, char * _target_name, FileStorageFormat _format, VariableType _type ) {

    if ( !_environment->currentStorage ) {
        CRITICAL_STORAGE_NOT_OPENED();
    }

    FileStorage * fileStorage = malloc( sizeof( FileStorage ) );
    memset( fileStorage, 0, sizeof ( FileStorage ) );

    fileStorage->id = UNIQUE_ID;

    fileStorage->sourceName = strdup( _source_name );
    if ( _target_name ) {
        fileStorage->targetName = strdup( _target_name );
    } else {
        fileStorage->targetName = basename( _source_name );
    }

    switch( _format ) {
        case FSF_BINARY: {
            FILE * file = fopen( _source_name, "rb" );
            if ( !file ) {
                CRITICAL_DLOAD_MISSING_FILE( _source_name );
            }
            fseek( file, 0, SEEK_END );
            int size = ftell( file );
            fseek( file, 0, SEEK_SET );
            fclose( file );
            fileStorage->size = size;
            break;
        }
        case FSF_CSV: {
            int size, count;
            fileStorage->content = file_read_csv( _environment, _source_name, _type, &size, &count );
            fileStorage->size = size;
            break;
        }
    }

    if ( ! _environment->currentStorage->files ) {
        _environment->currentStorage->files = fileStorage;
    } else {
        FileStorage * first = _environment->currentStorage->files;
        while( first->next ) {
            first = first->next;
        }
        first->next = fileStorage;
    }

    _environment->currentFileStorage = fileStorage;

}

/****************************************************************************
 * UNIT TEST SECTION 
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_file_storage_default( ) {

    Environment * environment = test_initialize_environment();
    assert( environment->currentFileStorage == NULL );

}

int test_file_storage_basic( ) {

    char * fileName = tmpnam( NULL );
    FILE * fh = fopen( fileName, "wb" );
    fwrite( "TEST", 4, 1, fh );
    fclose( fh );

    Environment * environment = test_initialize_environment();
    begin_storage( environment, "TEST", NULL );
    file_storage( environment, fileName, NULL, FSF_BINARY, VT_STRING /* simply ignored */ );
    end_storage( environment );
    assert( environment->currentFileStorage != NULL );
    assert( environment->currentFileStorage->id != 0 );
    assert( strcmp( environment->currentFileStorage->sourceName, fileName ) == 0 );
    assert( strcmp( environment->currentFileStorage->targetName, basename( fileName ) ) == 0 );
    assert( environment->currentFileStorage->size == 4 );
    assert( environment->currentFileStorage->variable == NULL );
    assert( environment->currentFileStorage->content == NULL );
    assert( environment->currentFileStorage->next == NULL );

    remove(fileName);
    
}

int test_file_storage_target_name( ) {

    char * fileName = tmpnam( NULL );
    FILE * fh = fopen( fileName, "wb" );
    fwrite( "TEST", 4, 1, fh );
    fclose( fh );

    Environment * environment = test_initialize_environment();
    begin_storage( environment, "TEST", NULL );
    file_storage( environment, fileName, "pippero.txt", FSF_BINARY, VT_STRING /* simply ignored */ );
    end_storage( environment );
    assert( environment->currentFileStorage != NULL );
    assert( environment->currentFileStorage->id != 0 );
    assert( strcmp( environment->currentFileStorage->sourceName, fileName ) == 0 );
    assert( strcmp( environment->currentFileStorage->targetName, "pippero.txt" ) == 0 );
    assert( environment->currentFileStorage->size == 4 );
    assert( environment->currentFileStorage->variable == NULL );
    assert( environment->currentFileStorage->content == NULL );
    assert( environment->currentFileStorage->next == NULL );

    remove(fileName);

}

int test_file_storage_csv( ) {

    char content[5] = { 1, 2, 3, 4, 5 };

    char * fileName = tmpnam( NULL );
    FILE * fh = fopen( fileName, "wb" );
    fwrite( "1,2,3,4,5", 9, 1, fh );
    fclose( fh );

    Environment * environment = test_initialize_environment();
    begin_storage( environment, "TEST", NULL );
    file_storage( environment, fileName, "pippero.txt", FSF_CSV, VT_BYTE );
    end_storage( environment );
    assert( environment->currentFileStorage != NULL );
    assert( environment->currentFileStorage->id != 0 );
    assert( strcmp( environment->currentFileStorage->sourceName, fileName ) == 0 );
    assert( strcmp( environment->currentFileStorage->targetName, "pippero.txt" ) == 0 );
    assert( environment->currentFileStorage->size == 5 );
    assert( environment->currentFileStorage->variable == NULL );
    assert( memcmp( environment->currentFileStorage->content, content, 5 ) == 0 );
    assert( environment->currentFileStorage->next == NULL );

    remove(fileName);

}

int suite_file_storage( ) {

    test_file_storage_default( );
    test_file_storage_basic( );
    test_file_storage_target_name( );
    test_file_storage_csv( );

}

#endif
