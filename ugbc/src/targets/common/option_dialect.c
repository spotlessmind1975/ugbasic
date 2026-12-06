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
 * @brief <b>OPTION DIALECT</b> instruction handling code
 * 
 * In principle, ugBASIC has a well-defined and specific syntax and semantics,
 * and it also incorporates the syntax of other dialects. However,
 * sometimes dialects conflict on specific aspects. In such cases, it is
 * not possible to automatically determine which behavior to follow. The
 * `OPTION DIALECT` pragma allows you to indicate what the interpretation of 
 * commands should be.
 *
 * Valid values are: <b>ATARI</b> or<b>ATARI BASIC</b> (`DI_ATARI_BASIC`) to enable ATARI 
 * BASIC behaviour, <b>ECB</b> or <b>EXTENDED COLOR BASIC</b> (`DI_ECB`) to enable 
 * Extended Color BASIC behaviour, <b>THOMSON</b> (`DI_THOMSON`) for Thomson BASIC,
 * <b>TSB</b> (`DI_TSB`) to enable Tuned Simons’ BASIC behaviour and
 * <b>UGBASIC</b> (`DI_UGBASIC`) to enable ugBASIC behaviour (default)
 * 
 * @param _environment Current calling environment
 * @param _dialect Dialect to adopt (enumeration)
 */

/* <usermanual>
@keyword OPTION DIALECT

@english
In principle, ugBASIC has a well-defined and specific syntax and semantics,
and it also incorporates the syntax of other dialects. However,
sometimes dialects conflict on specific aspects. In such cases, it is
not possible to automatically determine which behavior to follow. The
''OPTION DIALECT'' pragma allows you to indicate what the interpretation of 
commands should be.

Valid values are: ''ATARI'' or ''ATARI BASIC'' to enable ATARI 
BASIC behaviour, ''ECB'' or ''EXTENDED COLOR BASIC'' to enable Extended Color BASIC, 
''THOMSON'' to enable Thomson MO5/TO8, ''TSB'' to enable Tuned Simons’ BASIC behaviour and
''UGBASIC'' to enable ugBASIC behaviour (default).

@italian
In linea di principio, ugBASIC possiede una sintassi e una semantica ben definite 
e specifiche, ma incorpora anche la sintassi di altri dialetti. Tuttavia, a volte 
possono sorgere conflitti tra i vari dialetti in merito a specifici aspetti. 
In tali casi, non è possibile determinare automaticamente quale comportamento 
adottare. Il pragma ''OPTION DIALECT'' consente di specificare come debbano 
essere interpretati i comandi.

I valori validi sono: ''ATARI'' o ''ATARI BASIC'' per abilitare il 
comportamento di ATARI BASIC, ''ECB'' o ''EXTENDED COLOR BASIC'' per 
abilitare Extended Color BASIC, ''THOMSON'' per abilitare Thomson 
MO5/TO8, ''TSB'' per abilitare il comportamento di Tuned Simons’ BASIC 
e ''UGBASIC'' per abilitare il comportamento di ugBASIC (impostazione 
predefinita).

@syntax OPTION DIALECT dialect

@example OPTION DIALECT TSB

@target all
</usermanual> */

void option_dialect( Environment * _environment, Dialect _dialect ) {

    switch( _dialect ) {
        case DI_UGBASIC:
            _environment->optionExecAsGosub = 1;
            _environment->optionCallAsGoto = 0;
            _environment->colorImplicit = 0;
            _environment->centerWithoutNewLine = 0;
            _environment->vestigialConfig.clsImplicit = 0;
            _environment->joystickConfig.values = 0;
            _environment->defaultPenColor = DEFAULT_PEN_COLOR;
            _environment->defaultPaperColor = DEFAULT_PAPER_COLOR;
            _environment->graphicsAtariBasicEnabled = 0;
            _environment->lmarginAtariBasicEnabled = 0;
            _environment->drawUsingTsbSyntax = 0;
            break;
        case DI_TSB:
            _environment->optionExecAsGosub = 1;
            _environment->optionCallAsGoto = 1;
            _environment->colorImplicit = 1;
            _environment->centerWithoutNewLine = 1;
            _environment->vestigialConfig.clsImplicit = 1;
            _environment->joystickConfig.values = 1;
            _environment->defaultPenColor = DEFAULT_PEN_COLOR;
            _environment->defaultPaperColor = DEFAULT_PAPER_COLOR;
            _environment->graphicsAtariBasicEnabled = 0;
            _environment->lmarginAtariBasicEnabled = 0;
            _environment->drawUsingTsbSyntax = 1;
            break;
        case DI_ATARI_BASIC:
            _environment->optionExecAsGosub = 1;
            _environment->optionCallAsGoto = 0;
            _environment->colorImplicit = 1;
            _environment->vestigialConfig.clsImplicit = 0;
            _environment->centerWithoutNewLine = 0;
            _environment->joystickConfig.values = 0;
            _environment->defaultPenColor = 0xca;
            _environment->defaultPaperColor = 0x94;
            _environment->graphicsAtariBasicEnabled = 1;
            _environment->lmarginAtariBasicEnabled = 1;
            _environment->consoleUsed = 1; // It depends on "lmarginAtariBasicEnabled = 1"
            _environment->drawUsingTsbSyntax = 0;
            break;
        case DI_ECB:
            _environment->optionExecAsGosub = 0;
            _environment->optionCallAsGoto = 1;
            _environment->colorImplicit = 0;
            _environment->centerWithoutNewLine = 0;
            _environment->vestigialConfig.clsImplicit = 0;
            _environment->joystickConfig.values = 0;
            _environment->defaultPenColor = DEFAULT_PEN_COLOR;
            _environment->defaultPaperColor = DEFAULT_PAPER_COLOR;
            _environment->graphicsAtariBasicEnabled = 0;
            _environment->lmarginAtariBasicEnabled = 0;
            _environment->drawUsingTsbSyntax = 0;
            break;
        case DI_THOMSON:
            _environment->optionExecAsGosub = 0;
            _environment->optionCallAsGoto = 1;
            _environment->colorImplicit = 0;
            _environment->centerWithoutNewLine = 0;
            _environment->vestigialConfig.clsImplicit = 0;
            _environment->joystickConfig.values = 0;
            _environment->defaultPenColor = DEFAULT_PEN_COLOR;
            _environment->defaultPaperColor = DEFAULT_PAPER_COLOR;
            _environment->graphicsAtariBasicEnabled = 0;
            _environment->lmarginAtariBasicEnabled = 0;
            _environment->drawUsingTsbSyntax = 0;
            break;
    }

    if ( !_environment->clsCalledOnce ) {
        _environment->clsCalledOnce = 1;
        cls( _environment, NULL );
    }

}

/****************************************************************************
 * UNIT TEST SECTION 
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_option_dialect_default( ) {

    Environment * environment = test_initialize_environment();
    assert( environment->optionExecAsGosub == 1 );

}

int test_option_dialect_ugbasic( ) {

    Environment * environment = test_initialize_environment();
    option_dialect( environment, DI_UGBASIC );
    assert( environment->optionExecAsGosub == 1 );
    assert( environment->optionCallAsGoto == 0 );
    assert( environment->colorImplicit == 0 );
    assert( environment->centerWithoutNewLine == 0 );
    assert( environment->vestigialConfig.clsImplicit == 0 );
    assert( environment->joystickConfig.values == 0 );
    assert( environment->defaultPenColor == DEFAULT_PEN_COLOR );
    assert( environment->defaultPaperColor == DEFAULT_PAPER_COLOR );
    assert( environment->graphicsAtariBasicEnabled == 0 );
    assert( environment->lmarginAtariBasicEnabled == 0 );
    assert( environment->drawUsingTsbSyntax == 0 );

}

int test_option_dialect_tsb( ) {

    Environment * environment = test_initialize_environment();
    option_dialect( environment, DI_TSB );
    assert( environment->optionExecAsGosub == 1 );
    assert( environment->optionCallAsGoto == 1 );
    assert( environment->colorImplicit == 1 );
    assert( environment->centerWithoutNewLine == 1 );
    assert( environment->vestigialConfig.clsImplicit == 1 );
    assert( environment->joystickConfig.values == 1 );
    assert( environment->defaultPenColor == DEFAULT_PEN_COLOR );
    assert( environment->defaultPaperColor == DEFAULT_PAPER_COLOR );
    assert( environment->graphicsAtariBasicEnabled == 0 );
    assert( environment->lmarginAtariBasicEnabled == 0 );
    assert( environment->drawUsingTsbSyntax == 1 );

}

int test_option_dialect_atari_basic( ) {

    Environment * environment = test_initialize_environment();
    option_dialect( environment, DI_ATARI_BASIC );
    assert( environment->optionExecAsGosub == 1 );
    assert( environment->optionCallAsGoto == 0 );
    assert( environment->colorImplicit == 1 );
    assert( environment->centerWithoutNewLine == 0 );
    assert( environment->vestigialConfig.clsImplicit == 0 );
    assert( environment->defaultPenColor == 0xca );
    assert( environment->defaultPaperColor == 0x94 );
    assert( environment->graphicsAtariBasicEnabled == 1 );
    assert( environment->lmarginAtariBasicEnabled == 1 );
    assert( environment->consoleUsed == 1 );
    assert( environment->drawUsingTsbSyntax == 0 );

}

int test_option_dialect_ecb( ) {

    Environment * environment = test_initialize_environment();
    option_dialect( environment, DI_ECB );
    assert( environment->optionExecAsGosub == 0 );
    assert( environment->optionCallAsGoto == 1 );
    assert( environment->colorImplicit == 0 );
    assert( environment->centerWithoutNewLine == 0 );
    assert( environment->vestigialConfig.clsImplicit == 0 );
    assert( environment->joystickConfig.values == 0 );
    assert( environment->defaultPenColor == DEFAULT_PEN_COLOR );
    assert( environment->defaultPaperColor == DEFAULT_PAPER_COLOR );
    assert( environment->graphicsAtariBasicEnabled == 0 );
    assert( environment->lmarginAtariBasicEnabled == 0 );
    assert( environment->drawUsingTsbSyntax == 0 );

}

int test_option_dialect_thomson( ) {

    Environment * environment = test_initialize_environment();
    option_dialect( environment, DI_THOMSON );
    assert( environment->optionExecAsGosub == 0 );
    assert( environment->optionCallAsGoto == 1 );
    assert( environment->colorImplicit == 0 );
    assert( environment->centerWithoutNewLine == 0 );
    assert( environment->vestigialConfig.clsImplicit == 0 );
    assert( environment->joystickConfig.values == 0 );
    assert( environment->defaultPenColor == DEFAULT_PEN_COLOR );
    assert( environment->defaultPaperColor == DEFAULT_PAPER_COLOR );
    assert( environment->graphicsAtariBasicEnabled == 0 );
    assert( environment->lmarginAtariBasicEnabled == 0 );
    assert( environment->drawUsingTsbSyntax == 0 );

}

int test_OPTION_DIALECT_ugbasic( ) {

    Environment * environment = test_source_file( "OPTION DIALECT UGBASIC" );

    assert( environment->optionExecAsGosub == 1 );
    assert( environment->optionCallAsGoto == 0 );
    assert( environment->colorImplicit == 0 );
    assert( environment->centerWithoutNewLine == 0 );
    assert( environment->vestigialConfig.clsImplicit == 0 );
    assert( environment->joystickConfig.values == 0 );
    assert( environment->defaultPenColor == DEFAULT_PEN_COLOR );
    assert( environment->defaultPaperColor == DEFAULT_PAPER_COLOR );
    assert( environment->graphicsAtariBasicEnabled == 0 );
    assert( environment->lmarginAtariBasicEnabled == 0 );
    assert( environment->drawUsingTsbSyntax == 0 );

}

int test_OPTION_DIALECT_tsb( ) {

    Environment * environment = test_source_file( "OPTION DIALECT TSB" );

    assert( environment->optionExecAsGosub == 1 );
    assert( environment->optionCallAsGoto == 1 );
    assert( environment->colorImplicit == 1 );
    assert( environment->centerWithoutNewLine == 1 );
    assert( environment->vestigialConfig.clsImplicit == 1 );
    assert( environment->joystickConfig.values == 1 );
    assert( environment->defaultPenColor == DEFAULT_PEN_COLOR );
    assert( environment->defaultPaperColor == DEFAULT_PAPER_COLOR );
    assert( environment->graphicsAtariBasicEnabled == 0 );
    assert( environment->lmarginAtariBasicEnabled == 0 );
    assert( environment->drawUsingTsbSyntax == 1 );

}

int test_OPTION_DIALECT_atari_basic( ) {

    Environment * environment = test_source_file( "OPTION DIALECT ATARI BASIC" );

    assert( environment->optionExecAsGosub == 1 );
    assert( environment->optionCallAsGoto == 0 );
    assert( environment->colorImplicit == 1 );
    assert( environment->centerWithoutNewLine == 0 );
    assert( environment->vestigialConfig.clsImplicit == 0 );
    assert( environment->defaultPenColor == 0xca );
    assert( environment->defaultPaperColor == 0x94 );
    assert( environment->graphicsAtariBasicEnabled == 1 );
    assert( environment->lmarginAtariBasicEnabled == 1 );
    assert( environment->consoleUsed == 1 );
    assert( environment->drawUsingTsbSyntax == 0 );

    environment = test_source_file( "OPTION DIALECT ATARI" );

    assert( environment->optionExecAsGosub == 1 );
    assert( environment->optionCallAsGoto == 0 );
    assert( environment->colorImplicit == 1 );
    assert( environment->centerWithoutNewLine == 0 );
    assert( environment->vestigialConfig.clsImplicit == 0 );
    assert( environment->defaultPenColor == 0xca );
    assert( environment->defaultPaperColor == 0x94 );
    assert( environment->graphicsAtariBasicEnabled == 1 );
    assert( environment->lmarginAtariBasicEnabled == 1 );
    assert( environment->consoleUsed == 1 );
    assert( environment->drawUsingTsbSyntax == 0 );

}

int test_OPTION_DIALECT_ecb( ) {

    Environment * environment = test_source_file( "OPTION DIALECT ECB" );

    assert( environment->optionExecAsGosub == 0 );
    assert( environment->optionCallAsGoto == 1 );
    assert( environment->colorImplicit == 0 );
    assert( environment->centerWithoutNewLine == 0 );
    assert( environment->vestigialConfig.clsImplicit == 0 );
    assert( environment->joystickConfig.values == 0 );
    assert( environment->defaultPenColor == DEFAULT_PEN_COLOR );
    assert( environment->defaultPaperColor == DEFAULT_PAPER_COLOR );
    assert( environment->graphicsAtariBasicEnabled == 0 );
    assert( environment->lmarginAtariBasicEnabled == 0 );
    assert( environment->drawUsingTsbSyntax == 0 );

}

int test_OPTION_DIALECT_thomson( ) {

    Environment * environment = test_source_file( "OPTION DIALECT THOMSON" );

    assert( environment->optionExecAsGosub == 0 );
    assert( environment->optionCallAsGoto == 1 );
    assert( environment->colorImplicit == 0 );
    assert( environment->centerWithoutNewLine == 0 );
    assert( environment->vestigialConfig.clsImplicit == 0 );
    assert( environment->joystickConfig.values == 0 );
    assert( environment->defaultPenColor == DEFAULT_PEN_COLOR );
    assert( environment->defaultPaperColor == DEFAULT_PAPER_COLOR );
    assert( environment->graphicsAtariBasicEnabled == 0 );
    assert( environment->lmarginAtariBasicEnabled == 0 );
    assert( environment->drawUsingTsbSyntax == 0 );

}

int suite_option_dialect( ) {

    test_option_dialect_default( );
    test_option_dialect_ugbasic( );
    test_option_dialect_tsb( );
    test_option_dialect_atari_basic( );
    test_option_dialect_ecb( );
    test_option_dialect_thomson( );

    test_OPTION_DIALECT_ugbasic( );
    test_OPTION_DIALECT_tsb( );
    test_OPTION_DIALECT_atari_basic( );
    test_OPTION_DIALECT_ecb( );
    test_OPTION_DIALECT_thomson( );

}

#endif