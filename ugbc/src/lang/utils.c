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

#include "../ugbc.h"
#include <ctype.h>

/**
 * @brief Check if assembly line is a comment (or not)
 *
 * This routine checks whether or not a given assembly line 
 * is a comment. Assembly comments begin with a ";", preceded 
 * by zero or more spaces or tabs. Any other character or 
 * occurrence means the line is considered significant, 
 * rather than a comment.
 *
 * @param _line Line to check
 * @return 1 = comment; 0 = assembly
 */
int assembly_line_is_a_comment( const char * _line ) {
    if ( ! *_line ) {
        return 1;
    }
    if ( *_line == '\r' || *_line == '\n' ) {
        return 1;
    }
    while( * _line ) {
        if ( *_line == ' ' || *_line == '\t' ) { 
            ++_line;
        } else if ( *_line == ';' ) {
            return 1;
        } else {
            return 0;
        }
    }
    return 0;
}

/**
 * @brief Look for a substring inside a string, case insensitive.
 *
 * The function searches for the first occurrence of a substring (`_needle`) 
 * within a main string (`_haystack`), ignoring the difference between uppercase 
 * and lowercase letters (case-insensitive). It is not part of the standard C 
 * library (`<string.h>`), but rather a utility function. It replicates the 
 * behavior of `strstr` while adding a case-insensitive comparison (similar 
 * to `strcasestr` on POSIX/GNU systems).
 *
 * @param _haystack Pointer to the string in which to perform the search (remains unmodified 
 *           by the function).
 * @param _needle Pointer to the substring to search for (remains unmodified by the 
 *           function).
 * @return Pointer to the first character in `_x` where the match with `_y` begins, 
 *         or `NULL` if `_y` is not present in `_x`.
 */
const char* strstrcase( const char * _haystack, const char * _needle ) {
    int equal = 0;
    while (*_haystack != '\0' && !equal) {
        if ((*_haystack == *_needle) ) {

            int done = 0;
            const char *cX = _haystack, *cY = _needle;

            while (*cX && *cY && !done) {
                if (tolower(*cX) != tolower(*cY)) {
                    done = 1;
                } else {
                    cX++;
                    cY++;
                }
            }
            
            equal = (*cY == '\0');
        }
        _haystack++;
    }
 
    return (*_haystack == '\0') ? NULL : _haystack;
}

/**
 * @brief Look for last occurrence inside a string
 *
 * The function searches for the last occurrence of the substring `_needle` 
 * within the string `_haystack`. Unlike the standard `strstr` function (which 
 * returns a pointer to the first occurrence) or `strrchr` (which searches 
 * for the last occurrence of a single character), `strrstr` locates the 
 * beginning of the final complete match of a sequence of characters.
 * This function is not part of the ISO C standard or POSIX. It is a utility 
 * function.
 *
 * @param _haystack The main string in which to perform the search.
 * @param _needle The substring to search for.
 * @return Pointer to the first character of the last occurrence of `_needle`
 *         found in `_haystack`. Returns `NULL` if `_needle` is not present in 
 *         `_haystack` (or if either pointer is `NULL`). If `_needle` is an 
 *         empty string, it returns a pointer associated with `_haystack` 
 */
const char *strrstr(const char *_haystack, const char *_needle)
{
    if (*_needle == '\0')
        return (char *) _haystack;

    char *result = NULL;
    for (;;) {
        char *p = strstr(_haystack, _needle);
        if (p == NULL)
            break;
        result = p;
        _haystack = p + 1;
    }

    return result;
}

/****************************************************************************
 * UNIT TEST SECTION 
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_assembly_line_is_a_comment_true( ) {

    char comment1[] = "; hello!";
    char comment2[] = "\t; hello!";
    char comment3[] = "    \t; hello!";

    assert( assembly_line_is_a_comment( comment1 ) == 1 );
    assert( assembly_line_is_a_comment( comment2 ) == 1 );
    assert( assembly_line_is_a_comment( comment3 ) == 1 );

}

int test_assembly_line_is_a_comment_false( ) {

    char asm1[] = "LDA #42";
    char asm2[] = "LD A, (HL) ; read here";
    char asm3[] = "CMPX #$4200";

    assert( assembly_line_is_a_comment( asm1 ) == 0 );
    assert( assembly_line_is_a_comment( asm2 ) == 0 );
    assert( assembly_line_is_a_comment( asm3 ) == 0 );

}

int test_strstrcase( ) {

    char string[] = "esempio.midi.MIDI";
    char needle1[] = "mid";
    char needle2[] = "MID";
    char needle3[] = "test";

    assert( strstrcase( string, needle1 ) != NULL );
    assert( strstrcase( string, needle2 ) != NULL );
    assert( strstrcase( string, needle3 ) == NULL );

}

int test_strrstr( ) {

    char string[] = "esempio.midi.MIDI";
    char needle1[] = "mid";
    char needle2[] = "MID";
    char needle3[] = "test";

    assert( strcmp( strrstr( string, needle1 ), "midi.MIDI" ) == 0 );
    assert( strcmp( strrstr( string, needle2 ), "MIDI" ) == 0 );
    assert( strrstr( string, needle3 ) == NULL );

}

int suite_utils( ) {

    // assembly_line_is_a_comment
    test_assembly_line_is_a_comment_true( );
    test_assembly_line_is_a_comment_false( );

    // strstrcase
    test_strstrcase( );

    // strrstr
    test_strrstr( );
}

#endif