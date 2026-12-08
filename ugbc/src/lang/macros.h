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

/**
 * @brief Conditional macro for 1 bit data type
 */
#define VT_BW_1BIT( t, v )              ( ( (t) == (v) ) ? 1 : 0 )

/**
 * @brief Conditional macro for 8 bit data type
 */
#define VT_BW_8BIT( t, v )              ( ( (t) == (v) ) ? 8 : 0 )

/**
 * @brief Conditional macro for 16 bit data type
 */
#define VT_BW_16BIT( t, v )             ( ( (t) == (v) ) ? 16 : 0 )

/**
 * @brief Conditional macro for 24 bit data type
 */
#define VT_BW_24BIT( t, v )             ( ( (t) == (v) ) ? 24 : 0 )

/**
 * @brief Conditional macro for 32 bit data type
 */
#define VT_BW_32BIT( t, v )             ( ( (t) == (v) ) ? 32 : 0 )

/**
 * @brief Conditional macro for 40 bit data type
 */
#define VT_BW_40BIT( t, v )             ( ( (t) == (v) ) ? 40 : 0 )

/**
 * @brief Conditional macro for 64 bit data type
 */
#define VT_BW_64BIT( t, v )             ( ( (t) == (v) ) ? 64 : 0 )

/**
 * @brief Conditional macro for 80 bit data type
 */
#define VT_BW_80BIT( t, v )             ( ( (t) == (v) ) ? 80 : 0 )

/**
 * @brief Conditional macro for 128 bit data type
 */
#define VT_BW_128BIT( t, v )             ( ( (t) == (v) ) ? 128 : 0 )

/**
 * @brief Macro for bit calculation of any specific data type
 *
 * This macro determines the bit-width associated with a type identifier `t` 
 * (such as `VT_*` codes/types) by summing the contributions from a series 
 * of matching macros for 1-, 8-, 16-, and 32-bit widths.
 * Each line invokes a macro of the form `VT_BW_NBIT( t, VT_... )` (where `N` 
 * represents the bit-width: `1`, `8`, `16`, or `32`), which returns the 
 * bit-width if `t` matches that type, or `0` otherwise.
 * Types that are larger or otherwise unlisted are not included in the sum 
 * and will result in `0`.
 */
#define VT_BITWIDTH( t ) \
        ( \
            VT_BW_1BIT( t, VT_BIT ) + \
            VT_BW_8BIT( t, VT_CHAR ) + \
            VT_BW_8BIT( t, VT_BYTE ) + \
            VT_BW_8BIT( t, VT_SBYTE ) + \
            VT_BW_8BIT( t, VT_COLOR ) + \
            VT_BW_8BIT( t, VT_THREAD ) + \
            VT_BW_16BIT( t, VT_WORD ) + \
            VT_BW_16BIT( t, VT_SWORD ) + \
            VT_BW_16BIT( t, VT_ADDRESS ) + \
            VT_BW_16BIT( t, VT_POSITION ) + \
            VT_BW_32BIT( t, VT_DWORD ) + \
            VT_BW_32BIT( t, VT_SDWORD ) \
        )

/**
 * @brief Calculate the optimal data type to store both given data type
 */
#define VT_MAX_BITWIDTH_TYPE( a, b ) \
        ( \
            ( ( a == VT_FLOAT ) || ( b == VT_FLOAT ) ) ? \
                ( VT_FLOAT ) : \
                ( ( a == VT_NUMBER ) || ( b == VT_NUMBER ) ) ? \
                    ( VT_NUMBER ) : \
                    ( VT_BITWIDTH( a ) > VT_BITWIDTH( b ) ) ? ( a ) : ( b )  \
        )

/**
 * @brief Calculate the optimal data type to store FLOAT data type
 */
#define VT_MAX_FLOAT_BITWIDTH_TYPE( a, b ) \
        ( ( VT_FLOAT_BITWIDTH( a ) > VT_FLOAT_BITWIDTH( b ) ) ? ( a ) : ( b ) )

/**
 * @brief Macro to retrieve the sign of the data type
 *
 * This macro checks whether a type identifier `t` corresponds to a signed type 
 * (or one that is typically signed) within the `VT_*` set of types. It returns 
 * a logical true value (`1` / non-zero) if `t` matches any of the listed types, 
 * and false (`0`) otherwise. Unsigned types (such as `VT_BYTE`, `VT_WORD`, `VT_DWORD`) 
 * or non-numeric/unlisted types will yield `0`.
 */
#define VT_SIGNED( t ) \
        ( \
            ( (t) == VT_SBYTE ) || \
            ( (t) == VT_SWORD ) || \
            ( (t) == VT_SDWORD ) || \
            ( (t) == VT_POSITION ) || \
            ( (t) == VT_FLOAT ) || \
            ( (t) == VT_NUMBER ) \
    )

/**
 * @brief Macro to convert a signed to unsigned datatype 
 *
 * This macro maps a type identifier `t` (from the `VT_*` family) to its unsigned 
 * counterpart if `t` is determined to be signed (according to `VT_SIGNED( t )`); 
 * otherwise, it leaves `t` unchanged. Since only the comparison corresponding to `t` 
 * yields a value other than `0`, the sum returns the selected target type.
 */
#define VT_UNSIGN( t ) \
            ( VT_SIGNED( t ) ? \
                ( \
                    ( ( (t) == (VT_SBYTE) ) ? VT_BYTE : 0 ) + \
                    ( ( (t) == (VT_SWORD) ) ? VT_WORD : 0 ) + \
                    ( ( (t) == (VT_SDWORD) ) ? VT_DWORD : 0 ) + \
                    ( ( (t) == (VT_POSITION) ) ? VT_WORD : 0 ) + \
                    ( ( (t) == (VT_FLOAT) ) ? VT_FLOAT : 0 ) + \
                    ( ( (t) == (VT_NUMBER) ) ? VT_NUMBER : 0 ) \
                ) \
            : t )

/**
 * @brief Macro to convert a unsigned to signed datatype 
 *
 * This macro maps a type identifier `t` (from the `VT_*` family) to its signed 
 * counterpart if `t` is determined to be unsigned (according to `VT_SIGNED( t )`); 
 * otherwise, it leaves `t` unchanged. Since only the comparison corresponding to `t` 
 * yields a value other than `0`, the sum returns the selected target type.
 */
#define VT_SIGN( t ) \
            ( ( ! VT_SIGNED( t ) ) ? \
                ( \
                    ( ( (t) == (VT_BIT) ) ? VT_BIT : 0 ) + \
                    ( ( (t) == (VT_BYTE) ) ? VT_SBYTE : 0 ) + \
                    ( ( (t) == (VT_WORD) ) ? VT_SWORD : 0 ) + \
                    ( ( (t) == (VT_DWORD) ) ? VT_SDWORD : 0 ) + \
                    ( ( (t) == (VT_FLOAT) ) ? VT_FLOAT : 0 ) + \
                    ( ( (t) == (VT_POSITION) ) ? VT_POSITION : 0 ) + \
                    ( ( (t) == (VT_ADDRESS) ) ? VT_ADDRESS : 0 ) + \
                    ( ( (t) == (VT_COLOR) ) ? VT_COLOR : 0 ) \
                ) \
            : t )

/**
 * @brief Macro to convert a 8 bit numeric constant to 2-complement form
 */
#define VT_SIGN_8BIT( v ) ( v < 0 ? ( ((~(unsigned char)(abs(v)))+1 ) ) : (v) )

/**
 * @brief Macro to convert a 16 bit numeric constant to 2-complement form
 */
#define VT_SIGN_16BIT( v ) ( v < 0 ? ( ((~(unsigned short)(abs(v)))+1 ) ) : (v) )

/**
 * @brief Macro to convert a 32 bit numeric constant to 2-complement form
 */
#define VT_SIGN_32BIT( v ) ( v < 0 ? ( (~((unsigned int) (abs(v)))+1 ) ) : (v) )

/**
 * @brief Macro to extend a 8 bit numeric constant to a signed form
 */
#define VT_ESIGN_8BIT( t, v ) ( VT_SIGNED(t) ? VT_SIGN_8BIT(v) : (v) )

/**
 * @brief Macro to extend a 16 bit numeric constant to a signed form
 */
#define VT_ESIGN_16BIT( t, v ) ( VT_SIGNED(t) ? VT_SIGN_16BIT(v) : (v) ) 

/**
 * @brief Macro to extend a 32 bit numeric constant to a signed form
 */
#define VT_ESIGN_32BIT( t, v ) ( VT_SIGNED(t) ? VT_SIGN_32BIT(v) : (v) ) 

/**
 * @brief Macro to convert a 8 bit numeric constant to 1-complement form
 */
#define VT_USIGN_8BIT( v ) (char)( ( v & 0x80 ) ? -( ((~((unsigned char)v)))+1 ) : (v) )

/**
 * @brief Macro to convert a 16 bit numeric constant to 1-complement form
 */
#define VT_USIGN_16BIT( v ) (short)( ( v & 0x8000 ) ? -( ((~((unsigned short)v)))+1 ) : (v) )

/**
 * @brief Macro to convert a 32 bit numeric constant to 1-complement form
 */
#define VT_USIGN_32BIT( v ) (int)( ( v & 0x80000000 ) ? -( ((~((unsigned int)v)))+1 ) : (v) )

/**
 * @brief Macro to compress a 8 bit numeric constant to a unsigned form
 */
#define VT_UNSIGN_8BIT( t, v ) ( VT_SIGNED(t) ? VT_USIGN_8BIT(v) : (v) )

/**
 * @brief Macro to compress a 16 bit numeric constant to a unsigned form
 */
#define VT_UNSIGN_16BIT( t, v ) ( VT_SIGNED(t) ? VT_USIGN_16BIT(v) : (v) ) 

/**
 * @brief Macro to compress a 32 bit numeric constant to a unsigned form
 */
#define VT_UNSIGN_32BIT( t, v ) ( VT_SIGNED(t) ? VT_USIGN_32BIT(v) : (v) ) 

/**
 * @brief Conditional macro for 2 power-of-2 / shifting
 */
#define VT_POW2_2( t, v )             ( ( (t) == (v) ) ? 2 : 0 )

/**
 * @brief Conditional macro for 3 power-of-2 / shifting
 */
#define VT_POW2_3( t, v )             ( ( (t) == (v) ) ? 3 : 0 )

/**
 * @brief Conditional macro for 4 power-of-2 / shifting
 */
#define VT_POW2_4( t, v )             ( ( (t) == (v) ) ? 4 : 0 )

/**
 * @brief Calculate an optimal shift value
 *
 * This macro calculates a shift value—or a representative number of bits—based 
 * on a given size or value `s`. It uses the base-2 logarithm (`log2(s)`) for cases 
 * where `s` is less than or equal to `2`, and `log2(s) + 1` for values ​​greater 
 * than `2`.
 */
#define VT_OPTIMAL_SHIFT( s )         ( (s<=2)?(log2(s)):(log2(s)+1) )

/**
 * @brief Conditional macro to represent a value
 */
#define VT_VALUE( v, t, d ) ( ( v == t ) ? d : 0 )

/**
 * @brief Macro to calculate the minimum value for a given data type
 */
#define VT_MIN( t ) ( \
        VT_VALUE( t, VT_BYTE, 0x00 ) + \
        VT_VALUE( t, VT_SBYTE, 0x80 ) + \
        VT_VALUE( t, VT_WORD, 0x0000 ) + \
        VT_VALUE( t, VT_SWORD, 0x8000 ) + \
        VT_VALUE( t, VT_DWORD, 0x00000000 ) + \
        VT_VALUE( t, VT_DWORD, 0x80000000 ) \
    )

/**
 * @brief Macro to calculate the maximum value for a given data type
 */
#define VT_MAX( t ) ( \
        VT_VALUE( t, VT_BYTE, 0xff ) + \
        VT_VALUE( t, VT_SBYTE, 0x7f ) + \
        VT_VALUE( t, VT_WORD, 0xffff ) + \
        VT_VALUE( t, VT_SWORD, 0x7fff ) + \
        VT_VALUE( t, VT_DWORD, 0xffffffff ) + \
        VT_VALUE( t, VT_DWORD, 0x7fffffff ) \
    )

/**
 * @brief Macro to understand if the data type can be directly assigned
 */
#define VT_DIRECT_ASSIGN( t ) ( \
        ( t == VT_BUFFER ) + \
        ( t == VT_IMAGE ) + \
        ( t == VT_IMAGES ) + \
        ( t == VT_TILESET ) + \
        ( t == VT_SEQUENCE ) + \
        ( t == VT_MOVIE ) + \
        ( t == VT_MUSIC ) + \
        ( t == VT_TILEMAP ) + \
        ( t == VT_DOJOKA ) + \
        ( t == VT_TYPE ) + \
        ( t == VT_COMPILED_IMAGE ) + \
        ( t == VT_COMPILED_IMAGES ) + \
        ( t == VT_COMPILED_SEQUENCE ) + \
        ( t == VT_SAMPLES ) \
    )

/**
 * @brief Macro to calculate the milliseconds for each VBL tick
 */
#define MS_PER_TICK_FOR_VOS( vos ) \
    ( \
        ( vos == VOS_NONE ) * 20 + \
        ( vos == VOS_PAL ) * 20 + \
        ( vos == VOS_NTSC ) * 16 \
    )

/**
 * @brief Macro to define a memory area
 */
#define MEMORY_AREA_DEFINE( _type, _start, _end ) \
    { \
        MemoryArea * memoryArea = malloc( sizeof( MemoryArea ) ); \
        memset( memoryArea, 0, sizeof( MemoryArea ) ) ; \
        memoryArea->id = UNIQUE_ID; \
        memoryArea->start = _start; \
        memoryArea->current = _start; \
        memoryArea->end = _end; \
        memoryArea->size = (_end-_start); \
        memoryArea->type = _type; \
        memoryArea->next = NULL; \
        MemoryArea * last = _environment->memoryAreas; \
        if ( last ) { \
            while( last->next ) { \
                last = last->next; \
            } \
            last->next = memoryArea; \
        } else { \
            _environment->memoryAreas = memoryArea; \
        } \
    }

/**
 * @brief Macro to define a screen mode.
 */
#define SCREEN_MODE_DEFINE( _id, _bitmap, _width, _height, _colors, _tile_width, _tile_height, _description ) \
    { \
        ScreenMode * screenMode = malloc( sizeof( ScreenMode ) ); \
        memset( screenMode, 0, sizeof( ScreenMode ) ) ; \
        screenMode->bitmap = _bitmap; \
        screenMode->id = _id; \
        screenMode->width = _width; \
        screenMode->height = _height; \
        screenMode->colors = _colors; \
        screenMode->tileWidth = _tile_width; \
        screenMode->tileHeight = _tile_height; \
        screenMode->score = 0; \
        screenMode->description = strdup( _description ); \
        screenMode->next = NULL; \
        ScreenMode * last = _environment->screenModes; \
        if ( last ) { \
            while( last->next ) { \
                last = last->next; \
            } \
            last->next = screenMode; \
        } else { \
            _environment->screenModes = screenMode; \
        } \
    }

/**
 * @brief Macro to generate unique ID
 *
 * This macro generates a unique, sequential numeric identifier during compilation 
 * and the internal execution. This macro is useful when creating names, labels, 
 * temporary variables, or internal references that must not collide with one 
 * another. Note that the value is incremented first and then used within the 
 * expression, to avoid the generation of 0 value.
 */
#define UNIQUE_ID            \
    ++((struct _Environment *)_environment)->uniqueId

/**
 * @brief Macro to generate unique ID for resources
 *
 * This macro generates a unique, sequential numeric identifier during compilation 
 * and the internal execution. This macro is useful when creating names, labels, 
 * temporary variables, or internal references that must not collide with one 
 * another. Note that the value is incremented first and then used within the 
 * expression, to avoid the generation of 0 value.
 */
#define UNIQUE_RESOURCE_ID   \
    ++((struct _Environment *)_environment)->uniqueResourceId

/**
 * @brief Macro to generate label
 *
 * This macro generates a unique, sequential label.
 */
#define MAKE_LABEL  \
    char label[32]; \
    sprintf( label, "_label%d", UNIQUE_ID);

/**
 * @brief Macro to check if the value is a valid multiplicator
 */
#define CHECK_POWEROF2_INVALID_MULTIPLACTOR2( value ) \
    if ( log2(value) != (int)log2(value) ) { \
        CRITICAL_INVALID_MULTIPLICATOR2(value); \
    }

/**
 * @brief Macro to check if the value is not zero.
 */
#define CHECK_NOTZERO_DIVISION_BY_ZERO( value ) \
    if ( value == 0 ) { \
        CRITICAL_DIVISION_BY_ZERO(); \
    }


#if defined(_DEBUG)

    /**
     * @brief Macro to generate a CRITICAL message without parameters.
     */
    #define CRITICAL( s ) { \
        char errorMessage[MAX_TEMPORARY_STORAGE*10]; \
        sprintf(errorMessage, "%s FILE: %s LINE: %d", s, __FILE__, __LINE__ ); \
        target_cleanup( ((struct _Environment *)_environment) ); \
        yyerror ( NULL, errorMessage ); \
    }

    /**
     * @brief Macro to generate a CRITICAL message with one (string) parameter.
     */
    #define CRITICAL2( s, v ) { \
        char errorMessage[MAX_TEMPORARY_STORAGE*10]; \
        sprintf(errorMessage, "%s (%s) FILE: %s LINE: %d", s, v, __FILE__, __LINE__ ); \
        target_cleanup( ((struct _Environment *)_environment) ); \
        yyerror ( NULL, errorMessage ); \
    }

    /**
     * @brief Macro to generate a CRITICAL message with one (integer) parameter.
     */
    #define CRITICAL2i( s, v ) { \
        char errorMessage[MAX_TEMPORARY_STORAGE*10]; \
        sprintf(errorMessage, "%s (%d) FILE: %s LINE: %d", s, v, __FILE__, __LINE__ ); \
        target_cleanup( ((struct _Environment *)_environment) ); \
        yyerror ( NULL, errorMessage ); \
    }

    /**
     * @brief Macro to generate a CRITICAL message with two (string) parameters.
     */
    #define CRITICAL3( s, v1, v2 ) { \
        char errorMessage[MAX_TEMPORARY_STORAGE*10]; \
        sprintf(errorMessage, "%s (%s, %s) FILE: %s LINE: %d", s, v1, v2, __FILE__, __LINE__ ); \
        target_cleanup( ((struct _Environment *)_environment) ); \
        yyerror ( NULL, errorMessage ); \
    }

    /**
     * @brief Macro to generate a CRITICAL message with two parameters, one string and one integer.
     */
    #define CRITICAL3i( s, v1, v2 ) { \
        char errorMessage[MAX_TEMPORARY_STORAGE*10]; \
        sprintf(errorMessage, "%s (%s, %d) FILE: %s LINE: %d", s, v1, v2, __FILE__, __LINE__ ); \
        target_cleanup( ((struct _Environment *)_environment) ); \
        yyerror ( NULL, errorMessage ); \
    }

    /**
     * @brief Macro to generate a CRITICAL message with two integer parameters.
     */
    #define CRITICAL3ii( s, v1, v2 ) { \
        char errorMessage[MAX_TEMPORARY_STORAGE*10]; \
        sprintf(errorMessage, "%s (%d, %d) FILE: %s LINE: %d", s, v1, v2, __FILE__, __LINE__ ); \
        target_cleanup( ((struct _Environment *)_environment) ); \
        yyerror ( NULL, errorMessage ); \
    }

    /**
     * @brief Macro to generate a CRITICAL message with three parameters, one string and two integer parameters.
     */
    #define CRITICAL4si( s, v, d1, d2 ) { \
        char errorMessage[MAX_TEMPORARY_STORAGE*10]; \
        sprintf(errorMessage, "%s (%s, %d, %d) FILE: %s LINE: %d", s, v, d1, d2, __FILE__, __LINE__ ); \
        target_cleanup( ((struct _Environment *)_environment) ); \
        yyerror ( NULL, errorMessage ); \
    }
    
#else
    #define CRITICAL( s ) { \
        char errorMessage[MAX_TEMPORARY_STORAGE*10]; \
        sprintf(errorMessage, "%s", s ); \
        target_cleanup( ((struct _Environment *)_environment) ); \
        yyerror ( NULL, errorMessage ); \
    }
    #define CRITICAL2( s, v ) { \
        char errorMessage[MAX_TEMPORARY_STORAGE*10]; \
        sprintf(errorMessage, "%s (%s)", s, v ); \
        target_cleanup( ((struct _Environment *)_environment) ); \
        yyerror ( NULL, errorMessage ); \
    }
    #define CRITICAL2i( s, v ) { \
        char errorMessage[MAX_TEMPORARY_STORAGE*10]; \
        sprintf(errorMessage, "%s (%d)", s, v ); \
        target_cleanup( ((struct _Environment *)_environment) ); \
        yyerror ( NULL, errorMessage ); \
    }
    #define CRITICAL3( s, v1, v2 ) { \
        char errorMessage[MAX_TEMPORARY_STORAGE*10]; \
        sprintf(errorMessage, "%s (%s, %s)", s, v1, v2 ); \
        target_cleanup( ((struct _Environment *)_environment) ); \
        yyerror ( NULL, errorMessage ); \
    }
    #define CRITICAL3i( s, v1, v2 ) { \
        char errorMessage[MAX_TEMPORARY_STORAGE*10]; \
        sprintf(errorMessage, "%s (%s, %d)", s, v1, v2 ); \
        target_cleanup( ((struct _Environment *)_environment) ); \
        yyerror ( NULL, errorMessage ); \
    }
    #define CRITICAL3ii( s, v1, v2 ) { \
        char errorMessage[MAX_TEMPORARY_STORAGE*10]; \
        sprintf(errorMessage, "%s (%d, %d)", s, v1, v2 ); \
        target_cleanup( ((struct _Environment *)_environment) ); \
        yyerror ( NULL, errorMessage ); \
    }
    #define CRITICAL4si( s, v, d1, d2 ) { \
        char errorMessage[MAX_TEMPORARY_STORAGE*10]; \
        sprintf(errorMessage, "%s (%s, %d, %d)", s, v, d1, d2 ); \
        target_cleanup( ((struct _Environment *)_environment) ); \
        yyerror ( NULL, errorMessage ); \
    }
#endif

/**
 * @brief Macro to generate a CRITICAL message during build without parameters.
 */
#define CRITICALB( s ) \
    fprintf(stderr, "CRITICAL ERROR during building of %s:\n\t%s\n", ((struct _Environment *)_environment)->sourceFileName, s ); \
    target_cleanup( ((struct _Environment *)_environment) ); \
    exit( EXIT_FAILURE );

/**
 * @brief Macro to generate a CRITICAL message during build with a string parameter.
 */
#define CRITICALB2( s, v ) \
    fprintf(stderr, "CRITICAL ERROR during building of %s:\n\t%s (%s)\n", ((struct _Environment *)_environment)->sourceFileName, s, v ); \
    target_cleanup( ((struct _Environment *)_environment) ); \
    exit( EXIT_FAILURE );

/**
 * @brief Macro to generate a CRITICAL message during build with an integer parameter.
 */
#define CRITICALB2i( s, v ) \
    fprintf(stderr, "CRITICAL ERROR during building of %s:\n\t%s (%d)\n", ((struct _Environment *)_environment)->sourceFileName, s, v ); \
    target_cleanup( ((struct _Environment *)_environment) ); \
    exit( EXIT_FAILURE );

/**
 * @brief Macro to generate a CRITICAL message during build with two string parameter.
 */
#define CRITICALB3( s, v1, v2 ) \
    fprintf(stderr, "CRITICAL ERROR during building of %s:\n\t%s (%s, %s)\n", ((struct _Environment *)_environment)->sourceFileName, s, v1, v2 ); \
    target_cleanup( ((struct _Environment *)_environment) ); \
    exit( EXIT_FAILURE );

/**
 * @brief Macro to generate a CRITICAL message during build with two integer parameter.
 */
#define CRITICALB3i( s, v1, v2 ) \
    fprintf(stderr, "CRITICAL ERROR during building of %s:\n\t%s (%s, %d)\n", ((struct _Environment *)_environment)->sourceFileName, s, v1, v2 ); \
    target_cleanup( ((struct _Environment *)_environment) ); \
    exit( EXIT_FAILURE );

/**
 * @brief Macro to generate a CRITICAL message during build with one string and two integer parameter.
 */
#define CRITICALB4si( s, v, d1, d2 ) \
    fprintf(stderr, "CRITICAL ERROR during building of %s:\n\t%s (%s, %d, %d)\n", ((struct _Environment *)_environment)->sourceFileName, s, v, d1, d2 ); \
    target_cleanup( ((struct _Environment *)_environment) ); \
    exit( EXIT_FAILURE );

/**
 * @brief Macro to generate a WARNING message without parameters.
 */
#define WARNING( s ) \
    if ( ((struct _Environment *)_environment)->warningsEnabled) { \
            yywarning(_environment, s ); \
    }

/**
 * @brief Macro to generate a WARNING message with one string parameter.
 */
#define WARNING2( s, v ) \
    if ( ((struct _Environment *)_environment)->warningsEnabled) { \
        char message[MAX_TEMPORARY_STORAGE]; \
        sprintf(message, "%s %s", s, v); \
        yywarning(_environment, message ); \
    }

/**
 * @brief Macro to generate a WARNING message with one integer parameter.
 */
#define WARNING2i( s, v ) \
    if ( ((struct _Environment *)_environment)->warningsEnabled) { \
        char message[MAX_TEMPORARY_STORAGE]; \
        sprintf(message, "%s %i", s, v); \
        yywarning(_environment, message ); \
    }

/**
 * @brief Macro to generate a WARNING message with two string parameters.
 */
#define WARNING3( s, v1, v2 ) \
    if ( ((struct _Environment *)_environment)->warningsEnabled) { \
        char message[MAX_TEMPORARY_STORAGE]; \
        sprintf(message, "%s %s %s", s, v1, v2); \
        yywarning(_environment, message ); \
    }

/** 
 * @brief Macro to output a (tabbed) line with no parameters and an optional new line.
 */
#define outline0n(n,s,r)     \
    { \
        int outsi; \
        for(outsi=0; outsi<n; ++outsi) \
            buffered_fputs(((Environment *)_environment), "\t", ((Environment *)_environment)->asmFile); \
        if ( ((Environment *)_environment)->emptyProcedure ) { \
            buffered_fputs(((Environment *)_environment), "\t; (excluded by ON target) : ", ((Environment *)_environment)->asmFile); \
        } \
        buffered_fputs(((Environment *)_environment), s,((Environment *)_environment)->asmFile); \
        if ( r ) { \
            buffered_fputs(((Environment *)_environment), "\n", ((Environment *)_environment)->asmFile); \
            if ( ! ((Environment *)_environment)->emptyProcedure ) { \
                ((Environment *)_environment)->producedAssemblyLines += assemblyLineIsAComment( s ) ? 0 : 1; \
            } \
        } \
    }

/** 
 * @brief Macro to output a (tabbed) line with one parameter and an optional new line.
 */
#define outline1n(n,s,a,r)   \
    { \
        int outsi; \
        for(outsi=0; outsi<n; ++outsi) \
            buffered_fputs(((Environment *)_environment), "\t", ((Environment *)_environment)->asmFile); \
        if ( ((Environment *)_environment)->emptyProcedure ) { \
            buffered_fputs(((Environment *)_environment), "\t; (excluded by ON target) : ", ((Environment *)_environment)->asmFile); \
        } \
        buffered_fprintf(((Environment *)_environment), ((Environment *)_environment)->asmFile, s, a); \
        if ( r ) { \
            buffered_fputs(((Environment *)_environment), "\n", ((Environment *)_environment)->asmFile); \
            if ( ! ((Environment *)_environment)->emptyProcedure ) { \
                ((Environment *)_environment)->producedAssemblyLines += assemblyLineIsAComment( s ) ? 0 : 1; \
            } \
        } \
    }

/** 
 * @brief Macro to output a (tabbed) line with two parameters and an optional new line.
 */
#define outline2n(n,s,a,b,r)   \
    { \
        int outsi; \
        for(outsi=0; outsi<n; ++outsi) \
            buffered_fputs(((Environment *)_environment), "\t", ((Environment *)_environment)->asmFile); \
        if ( ((Environment *)_environment)->emptyProcedure ) { \
            buffered_fputs(((Environment *)_environment), "\t; (excluded by ON target) : ", ((Environment *)_environment)->asmFile); \
        } \
        buffered_fprintf(((Environment *)_environment), ((Environment *)_environment)->asmFile, s, a, b); \
        if ( r ) { \
            buffered_fputs(((Environment *)_environment), "\n", ((Environment *)_environment)->asmFile); \
            if ( ! ((Environment *)_environment)->emptyProcedure ) { \
                ((Environment *)_environment)->producedAssemblyLines += assemblyLineIsAComment( s ) ? 0 : 1; \
            } \
        } \
    }

/** 
 * @brief Macro to output a (tabbed) line with three parameters and an optional new line.
 */
#define outline3n(n,s,a,b,c,r)   \
    { \
        int outsi; \
        for(outsi=0; outsi<n; ++outsi) \
            buffered_fputs(((Environment *)_environment), "\t", ((Environment *)_environment)->asmFile); \
        if ( ((Environment *)_environment)->emptyProcedure ) { \
            buffered_fputs(((Environment *)_environment), "\t; (excluded by ON target) : ", ((Environment *)_environment)->asmFile); \
        } \
        buffered_fprintf(((Environment *)_environment), ((Environment *)_environment)->asmFile, s, a, b, c); \
        if ( r ) { \
            buffered_fputs(((Environment *)_environment), "\n", ((Environment *)_environment)->asmFile); \
            if ( ! ((Environment *)_environment)->emptyProcedure ) { \
                ((Environment *)_environment)->producedAssemblyLines += assemblyLineIsAComment( s ) ? 0 : 1; \
            } \
        } \
    }

/** 
 * @brief Macro to output a (tabbed) line with four parameters and an optional new line.
 */
#define outline4n(n,s,a,b,c,d,r)   \
    { \
        int outsi; \
        for(outsi=0; outsi<n; ++outsi) \
            buffered_fputs(((Environment *)_environment), "\t", ((Environment *)_environment)->asmFile); \
        if ( ((Environment *)_environment)->emptyProcedure ) { \
            buffered_fputs(((Environment *)_environment), "\t; (excluded by ON target) : ", ((Environment *)_environment)->asmFile); \
        } \
        buffered_fprintf(((Environment *)_environment), ((Environment *)_environment)->asmFile, s, a, b, c, d); \
        if ( r ) { \
            buffered_fputs(((Environment *)_environment), "\n", ((Environment *)_environment)->asmFile); \
            if ( ! ((Environment *)_environment)->emptyProcedure ) { \
                ((Environment *)_environment)->producedAssemblyLines += assemblyLineIsAComment( s ) ? 0 : 1; \
            } \
        } \
    }

/** 
 * @brief Macro to output a (tabbed) line with five parameters and an optional new line.
 */
#define outline5n(n,s,a,b,c,d,e,r)   \
    { \
        int outsi; \
        for(outsi=0; outsi<n; ++outsi) \
            buffered_fputs(((Environment *)_environment), "\t", ((Environment *)_environment)->asmFile); \
        if ( ((Environment *)_environment)->emptyProcedure ) { \
            buffered_fputs(((Environment *)_environment), "\t; (excluded by ON target) : ", ((Environment *)_environment)->asmFile); \
        } \
        buffered_fprintf(((Environment *)_environment), ((Environment *)_environment)->asmFile, s, a, b, c, d, e); \
        if ( r ) { \
            buffered_fputs(((Environment *)_environment), "\n", ((Environment *)_environment)->asmFile); \
            if ( ! ((Environment *)_environment)->emptyProcedure ) { \
                ((Environment *)_environment)->producedAssemblyLines += assemblyLineIsAComment( s ) ? 0 : 1; \
            } \
        } \
    }

/** 
 * @brief Macro to output a (tabbed) line with six parameters and an optional new line.
 */
#define outline6n(n,s,a,b,c,d,e,f,r)   \
    { \
        int outsi; \
        for(outsi=0; outsi<n; ++outsi) \
            buffered_fputs(((Environment *)_environment), "\t", ((Environment *)_environment)->asmFile); \
        if ( ((Environment *)_environment)->emptyProcedure ) { \
            buffered_fputs(((Environment *)_environment), "\t; (excluded by ON target) : ", ((Environment *)_environment)->asmFile); \
        } \
        buffered_fprintf(((Environment *)_environment), ((Environment *)_environment)->asmFile, s, a, b, c, d, e, f); \
        if ( r ) { \
            buffered_fputs(((Environment *)_environment), "\n", ((Environment *)_environment)->asmFile); \
            if ( ! ((Environment *)_environment)->emptyProcedure ) { \
                ((Environment *)_environment)->producedAssemblyLines += assemblyLineIsAComment( s ) ? 0 : 1; \
            } \
        } \
    }

/** 
 * @brief Macro to output a (tabbed) line with zero parameters and an optional new line on linker's configuration.
 */
#define cfgline0n(n,s,r)     \
    { \
        int outsi; \
        for(outsi=0; outsi<n; ++outsi) \
            fputs("\t", ((Environment *)_environment)->configurationFile); \
        fputs(s,((Environment *)_environment)->configurationFile); \
        if ( r ) \
            fputs("\n", ((Environment *)_environment)->configurationFile); \
    }

/** 
 * @brief Macro to output a (tabbed) line with one parameter and an optional new line on linker's configuration.
 */
#define cfgline1n(n,s,a,r)   \
    { \
        int outsi; \
        for(outsi=0; outsi<n; ++outsi) \
            fputs("\t", ((Environment *)_environment)->configurationFile); \
        fprintf(((Environment *)_environment)->configurationFile, s, a); \
        if ( r ) \
            fputs("\n", ((Environment *)_environment)->configurationFile); \
    }

/** 
 * @brief Macro to output a (tabbed) line with two parameters and an optional new line on linker's configuration.
 */
#define cfgline2n(n,s,a,b,r)   \
    { \
        int outsi; \
        for(outsi=0; outsi<n; ++outsi) \
            fputs("\t", ((Environment *)_environment)->configurationFile); \
        fprintf(((Environment *)_environment)->configurationFile, s, a, b); \
        if ( r ) \
            fputs("\n", ((Environment *)_environment)->configurationFile); \
    }

/** 
 * @brief Macro to output a (tabbed) line with three parameters and an optional new line on linker's configuration.
 */
#define cfgline3n(n,s,a,b,c,r)   \
    { \
        int outsi; \
        for(outsi=0; outsi<n; ++outsi) \
            fputs("\t", ((Environment *)_environment)->configurationFile); \
        fprintf(((Environment *)_environment)->configurationFile, s, a, b, c); \
        if ( r ) \
            fputs("\n", ((Environment *)_environment)->configurationFile); \
    }

/** 
 * @brief Macro to output a (tabbed) line with four parameters and an optional new line on linker's configuration.
 */
#define cfgline4n(n,s,a,b,c,d,r)   \
    { \
        int outsi; \
        for(outsi=0; outsi<n; ++outsi) \
            fputs("\t", ((Environment *)_environment)->configurationFile); \
        fprintf(((Environment *)_environment)->configurationFile, s, a, b, c, d); \
        if ( r ) \
            fputs("\n", ((Environment *)_environment)->configurationFile); \
    }

/** 
 * @brief Macro to output a (tabbed) line with five parameters and an optional new line on linker's configuration.
 */
#define cfgline5n(n,s,a,b,c,d,e,r)   \
    { \
        int outsi; \
        for(outsi=0; outsi<n; ++outsi) \
            fputs("\t", ((Environment *)_environment)->configurationFile); \
        fprintf(((Environment *)_environment)->configurationFile, s, a, b, c, d, e); \
        if ( r ) \
            fputs("\n", ((Environment *)_environment)->configurationFile); \
    }

#endif
