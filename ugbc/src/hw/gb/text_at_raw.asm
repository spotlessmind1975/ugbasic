; /*****************************************************************************
;  * ugBASIC - an isomorphic BASIC language compiler for retrocomputers   *
;  *****************************************************************************
;  * Copyright 2021-2024 Marco Spedaletti (asimov@mclink.it)
;  *
;  * Licensed under the Apache License, Version 2.0 (the "License
;  * you may not use this file except in compliance with the License.
;  * You may obtain a copy of the License at
;  *
;  * http://www.apache.org/licenses/LICENSE-2.0
;  *
;  * Unless required by applicable law or agreed to in writing, software
;  * distributed under the License is distributed on an "AS IS" BASIS,
;  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
;  * See the License for the specific language governing permissions and
;  * limitations under the License.
;  *----------------------------------------------------------------------------
;  * Concesso in licenza secondo i termini della Licenza Apache, versione 2.0
;  * (la "Licenza è proibito usare questo file se non in conformità alla
;  * Licenza. Una copia della Licenza è disponibile all'indirizzo:
;  *
;  * http://www.apache.org/licenses/LICENSE-2.0
;  *
;  * Se non richiesto dalla legislazione vigente o concordato per iscritto,
;  * il software distribuito nei termini della Licenza è distribuito
;  * "COSì COM'è", SENZA GARANZIE O CONDIZIONI DI ALCUN TIPO, esplicite o
;  * implicite. Consultare la Licenza per il testo specifico che regola le
;  * autorizzazioni e le limitazioni previste dalla medesima.
;  ****************************************************************************/
;* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
;*                                                                             *
;*                         TEXT ROUTINES FOR GB                                *
;*                                                                             *
;*                          by Marco Spedaletti                                *
;*                                                                             *
;* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *

TEXTATRAWWRITECHAR:
    LD HL, (TEXTADDRESS)
    LD D, 0
    LD A, (YCURSYS)
    LD E, A
    SLA E
    RL D
    SLA E
    RL D
    SLA E
    RL D
    SLA E
    RL D
    SLA E
    RL D
    ADD HL,DE

    LD A, (XCURSYS)
    LD D, 0
    LD E,A
    ADD HL,DE

    CALL WAITSTATE

    LD A, C
    LD (HL), A
    RET

; Read a char from the text buffer to print.
; Input: DE - pointer to the string to print
;        C - characters left to print
; Output: DE is updated; C is updated
TEXTATRAWREADCHAR:
    LD A, (DE)
    INC DE
    DEC C
    RET

TEXTATBITMAPMODERAW:

    LD A, C
    CP 0
    JR NZ,TEXTATBMRAWGO
    RET

TEXTATBMRAWGO:

    LD A, 0
    LD (TABSTODRAW), A

TEXTATBMRAWSKIP:

    LD A, (CONSOLEX2)
    LD B, A
    LD A, (XCURSYS)
    CP B
    JR Z, TEXTATBMRAWLOOP
    JP NC, TEXTATBMRAWINCY
    JP TEXTATBMRAWLOOP

TEXTATBMRAWLOOP:

    LD A, (TABSTODRAW)
    CP 0
    JR Z,TEXTATBMRAWMAIN
    JP TEXTATBMRAWSKIPTAB

TEXTATBMRAWMAIN:
    CALL TEXTATRAWREADCHAR

    CP 31
    JR C,TEXTATBMRAWPARSE
    JP TEXTATBMRAWPRINT

TEXTATBMRAWPARSETAB:
    LD A, (TABCOUNT)
    LD B, A
    LD A, (XCURSYS)
TEXTATBMRAWPARSETAB2:
    CP B
    JR Z, TEXTATBMRAWPARSETAB3
    JR C, TEXTATBMRAWPARSETAB3
    SUB A, B
    JP TEXTATBMRAWPARSETAB2
TEXTATBMRAWPARSETAB3:
    LD B, A
    LD A, (TABCOUNT)
    SUB A, B
    LD (TABSTODRAW), A
    JP TEXTATBMRAWNEXT

TEXTATBMRAWPARSE:
    CP 13
    JR Z, TEXTATBMRAWPARSELF
    CP 10
    JR Z, TEXTATBMRAWPARSELF
    CP 9
    JR Z, TEXTATBMRAWPARSETAB
    CP 1
    JR Z, TEXTATBMRAWPARSEPEN
    CP 2
    JR Z, TEXTATBMRAWPARSEPAPER
    CP 3
    JR Z, TEXTATBMRAWCPARSECMOVE
    CP 4
    JR Z, TEXTATBMRAWPARSEAT
    CP 5
    JR Z, TEXTATBMRAWPARSECLS
    JP TEXTATBMRAWNEXT

TEXTATBMRAWPARSECLS:
    PUSH AF
    PUSH DE
    PUSH HL
    PUSH BC
    ; CALL CLSG
    POP BC
    POP HL
    POP DE
    POP AF
    JP TEXTATBMRAWNEXT

TEXTATBMRAWPARSELF:
    JP TEXTATBMRAWINCY

TEXTATBMRAWPARSEAT:
    LD A, (XCURSYS)
    LD B, A
    CALL TEXTATRAWREADCHAR
    SUB A, B
    LD B, A

@IF consoleUsed
    LD A, (CONSOLEX1)
@ELSE
    LD A, CONSOLEX1
@ENDIF

    ADD A, B
    LD (CLINEX), A
    LD A, (YCURSYS)
    LD B, A
    CALL TEXTATRAWREADCHAR
    SUB A, B
    LD B, A

@IF consoleUsed
    LD A, (CONSOLEY1)
@ELSE
    LD A, CONSOLEY1
@ENDIF

    ADD A, B
    LD (CLINEY), A
    JP TEXTATBMRAWCMOVE

TEXTATBMRAWPARSEPEN:
    CALL TEXTATRAWREADCHAR
    CP $FF
    JR NZ, TEXTATBMRAWPARSEPEN2
    LD A, 0
TEXTATBMRAWPARSEPEN2:
    LD (_PEN), A
    JP TEXTATBMRAWNEXT

TEXTATBMRAWPARSEPAPER:
    CALL TEXTATRAWREADCHAR
    LD (_PAPER), A
    JP TEXTATBMRAWNEXT

TEXTATBMRAWCPARSECMOVE:
    CALL TEXTATRAWREADCHAR
    LD (CLINEX), A
    CALL TEXTATRAWREADCHAR
    LD (CLINEY), A

TEXTATBMRAWCMOVE:
    PUSH BC
    LD A, (XCURSYS)
    LD B, A
    LD A, (CLINEX)
    ADD A, B
    PUSH AF
    
@IF consoleUsed
    LD A, (CONSOLEX1)
@ELSE
    LD A, CONSOLEX1
@ENDIF

    LD B, A
    POP AF
    CP B
    JR C, TEXTATBMRAWCMOVESKIPX
    PUSH AF
    LD A, (CONSOLEX2)
    LD B, A
    POP AF
    CP B
    JR Z, TEXTATBMRAWCMOVESKIPXA
    JR NC, TEXTATBMRAWCMOVESKIPX
TEXTATBMRAWCMOVESKIPXA:
    LD (XCURSYS), A

    LD A, (CLINEY)

TEXTATBMRAWCMOVESKIPX:
    LD B, A
    LD A, (YCURSYS)
    ADD A,B

TEXTATBMRAWCMOVESKIPX2:

    PUSH AF

@IF consoleUsed
    LD A, (CONSOLEY1)
@ELSE
    LD A, CONSOLEY1
@ENDIF

    LD B, A
    POP AF
    CP B
    JP C, TEXTATBMRAWCMOVESKIPYL2
    PUSH AF
    LD A, (CONSOLEY2)
    LD B, A
    POP AF
    CP B
    JR Z, TEXTATBMRAWCMOVESKIPYA
    JP NC, TEXTATBMRAWCMOVESKIPYL2
TEXTATBMRAWCMOVESKIPYA:
    LD (YCURSYS), A

TEXTATBMRAWCMOVESKIPYL2:
    POP BC
    JP TEXTATBMRAWNEXT

TEXTATBMRAWPRINT:

    PUSH HL
    PUSH DE
    PUSH BC

    LD C, A
    CALL TEXTATRAWWRITECHAR

    POP BC
    POP DE
    POP HL

    JP TEXTATBMRAWINCX

TEXTATBMRAWSKIPTAB:
    LD A, (TABSTODRAW)
    DEC A
    JR Z, TEXTATBMRAWSKIPTAB2
TEXTATBMRAWSKIPTAB2:
    LD (TABSTODRAW),A
    JP TEXTATBMRAWINCX

TEXTATBMRAWINCX:
    LD A, (XCURSYS)
    INC A
    LD (XCURSYS), A
    LD A, C
    CP 0
    JP Z, TEXTATBMRAWDONE
    LD A, (XCURSYS)
    PUSH AF
    LD A, (CONSOLEX2)
    LD B, A
    POP AF
    CP B
    JR Z, TEXTATBMRAWNEXT
    JR NC, TEXTATBMRAWINCY
    JP TEXTATBMRAWNEXT
TEXTATBMRAWINCY:

@IF consoleUsed
    LD A, (CONSOLEX1)
@ELSE
    LD A, CONSOLEX1
@ENDIF

    LD (XCURSYS), A
    LD A, (YCURSYS)
    INC A
    LD (YCURSYS), A
    PUSH AF
    LD A, (CONSOLEY2)
    LD B, A
    POP AF
    CP B

    JR Z, TEXTATBMRAWNEXT
    JR NC, TEXTATBMRAWSCROLLY
    JP TEXTATBMRAWNEXT
TEXTATBMRAWSCROLLY:

    PUSH AF
    PUSH BC
    PUSH DE
    PUSH HL
    ; CALL VSCROLLTUP
    POP HL
    POP DE
    POP BC
    POP AF

    LD A, (YCURSYS)
    DEC A
    LD (YCURSYS), A

TEXTATBMRAWNEXT:
    LD A, (TABSTODRAW)
    CP 0
    JR Z, TEXTATBMRAWXLOOP
    JP TEXTATBMRAWLOOP
TEXTATBMRAWXLOOP:
    LD A, C
    CP 0
    JR Z, TEXTATBMRAWDONE
    JP TEXTATBMRAWLOOP
TEXTATBMRAWDONE:

    RET
