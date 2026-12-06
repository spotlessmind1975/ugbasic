; /*****************************************************************************
;  * ugBASIC - an isomorphic BASIC language compiler for retrocomputers        *
;  *****************************************************************************
;  * Copyright 2021-2026 Marco Spedaletti (asimov@mclink.it)
;  *
;  * Licensed under the Apache License, Version 2.0 (the "License");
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
;  * (la "Licenza"); è proibito usare questo file se non in conformità alla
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
;*                      STARTUP ROUTINE FOR PC IBM WITH CGA                    *
;*                                                                             *
;*                             by Marco Spedaletti                             *
;*                                                                             *
;* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *

@IF timerUsed || ticksPerSecondUsed
PCCGATIMER:     dw  $0000
@ENDIF

TIMERISVC:
@IF deployed.timer
    CALL TIMERMANAGER
@ENDIF
@IF timerUsed || ticksPerSecondUsed
    PUSH DX
    MOV DX, [PCCGATIMER]
    INC DX
    MOV [PCCGATIMER], DX
    POP DX
@ENDIF
    IRET

@IF deployed.keyboard && !keyboardConfig.sync

KEYBOARDIRQSAVED:   dw 0, 0

@ENDIF

@IF ticksPerSecondUsed
@IF (videoOutputStandard == VOS_PAL) || (videoOutputStandard == VOS_NONE)
TICKSPERSECOND: DEFB     50
@ELSE
TICKSPERSECOND: DEFB     60
@ENDIF
@ELSE
@IF (videoOutputStandard == VOS_PAL) || (videoOutputStandard == VOS_NONE)
TICKSPERSECOND: EQU 50
@ELSE
TICKSPERSECOND: EQU 60
@ENDIF
@ENDIF

PCCGASTARTUP:
@IF ticksPerSecondUsed && ( videoOutputStandard == VOS_NONE )
    MOV AX, 50
    MOV [TICKSPERSECOND], AX
@ENDIF

@IF dataSegment
    MOV DX, DATAFIRSTSEGMENT
    MOV [DATAPTR], DX
@ENDIF

@IF deployed.fp

    FINIT
    WAIT

@ENDIF

    CLI 

    PUSH DS
    MOV DX, 0
    MOV DS, DX
    MOV WORD [0x1C * 4], TIMERISVC 
    MOV DX, CS
    MOV WORD [0x1C * 4 + 2], DX
    POP DS

@IF deployed.keyboard

@IF !keyboardConfig.sync

    PUSH DS
    MOV DX, 0
    MOV DS, DX
    MOV DX, WORD [9*4]
    MOV CX, WORD [9*4+2]
    POP DS
    MOV WORD [KEYBOARDIRQSAVED], DX
    MOV WORD [KEYBOARDIRQSAVED+2], CX
    PUSH DS
    MOV DX, 0
    MOV DS, DX
    MOV DX, KEYBOARDMANAGER
    MOV WORD [9*4], DX
    MOV DX, CS
    MOV WORD [9*4+2], DX
    POP DS

@ELSE

    CLI
    MOV AL, 2
    OUT 0x21, AL
    STI

@ENDIF

@ENDIF

    STI

    RET

@IF timerUsed || ticksPerSecondUsed

WAITTIMER:
    MOV AX, [PCCGATIMER]
WAITTIMERL1:
    CMP AX, [PCCGATIMER]
    JZ WAITTIMERL1
    DEC DX
    CMP DX, 0
    JNZ WAITTIMERL1
    RET

@ENDIF

@IF consoleUsed
CONSOLEX1: DB 0
CONSOLEY1: DB 0
CONSOLESA: DW 0
@ELSE
CONSOLEX1: EQU 0
CONSOLEY1: EQU 0
IFDEF TEXTADDRESS
    CONSOLESA: EQU TEXTADDRESS
ENDIF
@ENDIF

DOJOERROR:           DB   0
