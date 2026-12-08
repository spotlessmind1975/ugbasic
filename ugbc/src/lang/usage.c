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

 /**
 @brief Show usage and exit
 
 When using a CLI (Command Line Interface), you must pass a series of parameters (the 
 source file, the target, any optimization options). If the user makes a syntax error 
 or explicitly requests help, this function intervenes. This function lists all available 
 flags (e.g., `-t` for the target, `-o` for output, `-i` for includes, and so on). It 
 displays a list of all retrocomputers for which  ugBASIC can compile. Finally, 
 terminates the program, returning a status code to the operating system.

 @param _argc The number of parameters given on the command line.
 @param _argv The array of parameters given on the command line.
 */
void show_usage_and_exit( int _argc, char *_argv[] ) {

    printf("--------------------------------------------------\n");
    printf("ugBASIC Compiler v%s [target: %s]\n", UGBASIC_VERSION, targetDescription);
    printf("--------------------------------------------------\n");
    printf("Copyright 2021-2026 Marco Spedaletti (asimov@mclink.it)\n\n");
    printf("Licensed under the Apache License, Version 2.0 (the \"License\");\n");
    printf("you may not use this program except in compliance with the License.\n\n");

    printf("usage: %s [options] <source> [<asm>]\n\n", _argv[0] );

    printf("Options and parameters:\n\n" );

    printf("\t<source>     Input filename with ugBASIC source code\n" );
    printf("\t<asm>        Output filename with ASM source code (optional, if '-o' given)\n" );
    printf("\n" );

    printf("\t-1           Enable 10-liners mode\n" );
    printf("\t               It includes an execution shell and it enforces other.\n" );
    printf("\t               10-liners rules.\n" );
    printf("\t-a           Show statistics on assembly listing generated\n" );
    printf("\t-A <file>    Path to app maker\n" );
#if defined(__coco__) || defined(__coco3__) || defined(__cocob__) || defined(__coco3b__)
    printf("\t-b <file>    Path to DECB image tool\n" );
#endif
    printf("\t-c <file>    Output filename with linker configuration\n" );
    printf("\t-C <file>    Path to compiler\n" );
    printf("\t-d           Enable debugging of LOAD IMAGE\n" );
    printf("\t-e <modules> Embed specified modules instead of inline code\n" );
    printf("\t-E           Show stats of embedded modules\n" );
    printf("\t-f           Enable DOJO over virtualized FujiNet\n" );
    printf("\t-F           Enable DOJO over FujiNet\n" );
#if defined(__pc128op__) || defined(__mo5__) || defined(__to8__)
    printf("\t-G <type>    Type of gamma correction on PALETTE generation:\n" );
    printf("\t               none (0): no gamma correction\n" );
    printf("\t               type1 (1): algorithmic\n" );
    printf("\t               type2 (2): by threshold\n" );
#endif
    printf("\t-l <name>    Output filename with list of variables defined\n" );
#if defined(__zx__) || defined(__msx1__) || defined(__coleco__) || defined(__sc3000__) || defined(__sg1000__) || defined(__cpc__) || defined(__c128z__) || defined(__gb__) || defined(__vz200__)
    printf("\t-L <ignored> Output filename with assembly listing file\n" );
#else
    printf("\t-L <listing> Output filename with assembly listing file\n" );
#endif
    printf("\t-o <exe>     Output filename with final executable file for target\n" );
    printf("\t-O <type>    Output file format for target:\n" );
#if defined(__atari__) || defined(__atarixl__)
    printf("\t                xex - executable binary file\n" );
    printf("\t                atr - ATR disk image\n" );
#elif defined(__c64__) || defined(__vic20__)
    printf("\t                prg - program binary file\n" );
    printf("\t                d64 - D64 disk image\n" );
#elif defined(__c64reu__)
    printf("\t                d64 - D64 disk image\n" );
    printf("\t                reu - REU RAM espansion image\n" );
#elif defined(__c128__)
    printf("\t                prg - program binary file\n" );
    printf("\t                d64 - D64 disk image\n" );
#elif defined(__c128z__) || defined(__plus4__) || defined(__c16__)
    printf("\t                prg - program binary file\n" );
#elif defined(__coco__) || defined(__cocob__)
    printf("\t                bin    - COCO binary file\n" );
    printf("\t                dsk    - COCO disk basic (binary loader)\n" );
    printf("\t                ram    - COCO ram image for XRoar\n" );
#elif defined(__coco3__) || defined(__coco3b__)
    printf("\t                bin    - COCO binary file\n" );
    printf("\t                dsk    - COCO disk basic (binary loader)\n" );
    printf("\t                dskold - COCO disk basic (BASIC loader)\n" );
    printf("\t                ram    - COCO ram image for XRoar\n" );
#elif defined(__coleco__)
    printf("\t                rom - cartridge ROM\n" );
#elif defined(__cpc__)
    printf("\t                bin - binary image\n" );
    printf("\t                dsk - disk image\n" );
#elif defined(__d32__) || defined(__d32b__) || defined(__d64__) || defined(__d64b__) 
    printf("\t                bin - dragon dos binary file\n" );
#elif defined(__gb__)
    printf("\t                gb - cartridge ROM\n" );
#elif defined(__mo5__)
    printf("\t                k7 - K7 format\n" );
    printf("\t                k7o - K7 format (original algorithm)\n" );
#elif defined(__msx1__)
    printf("\t                rom - cartridge ROM\n" );
    printf("\t                dsk - DSK image\n" );
#elif defined(__pc128op__)
    printf("\t                sddrive - USBDRIVE compatible format\n" );
    printf("\t                k7 - K7 format\n" );
    printf("\t                k7o - K7 format (original algorithm)\n" );
#elif defined(__pc1403__)
    printf("\t                ram - RAM loadable by debugger\n" );
#elif defined(__pccga__)
    printf("\t                com - binary executable\n" );
#elif defined(__sc3000__) || defined(__sg1000__)
    printf("\t                rom - cartridge ROM\n" );
#elif defined(__to8__)
    printf("\t                k7 - K7 format\n" );
#elif defined(__vg5000__)
    printf("\t                k7 - K7 format\n" );
#elif defined(__vz200__)
    printf("\t                vz - file snapshot\n" );
#elif defined(__zx__)
    printf("\t                tap - tape file\n" );
#endif
    printf("\t-p <num>     Maximum number of peep hole optimizations passes (default: 16, 0 = disable)\n" );
    printf("\t-P <file>    Path to profile (-L needed)\n" );
    printf("\t-q <cycles>  Cycles for profiling (default: 1000000)\n" );
#if defined(__c64reu__) || defined(__to8__)
    printf("\t-R <size>    Size of expansion memory (in KB)\n" );
#endif
    printf("\t-s           Enforces sandbox running rules.\n" );
#if defined(__atari__) || defined(__atarixl__)
    printf("\t-t <file>    Path to DIR2ATR tool\n" );
#elif defined(__msx1__)
    printf("\t-t <file>    Path to DSKTOOLS tool\n" );
#elif defined(__pc1403__)
    printf("\t-t <file>    Path to ASLINK tool\n" );
#endif
    printf("\t-T <path>    Path to temporary path\n" );
    printf("\t-V           Output version (example: '%s')\n", UGBASIC_VERSION );
    printf("\t-v           Output generated files\n" );
    printf("\t-X <file>    Path to executer\n" );
    printf("\t-W           Enable warnings during compilation\n" );
    printf("\t-y           Enable BISON debugging\n" );
    printf("\n\n" );
    printf("Examples:\n" );
    printf("\tTo generate an assembly starting from basic source:\n" );
    printf("\t\t%s source.bas source.asm\n\n", _argv[0] );
    printf("To generate directly an executable:\n" );
    printf("\t\t%s -O %s -o source.%s source.bas\n\n", _argv[0], defaultExtension, defaultExtension );

    exit(EXIT_FAILURE);
}
