; /*****************************************************************************
;  * ugBASIC - an isomorphic BASIC language compiler for retrocomputers        *
;  *****************************************************************************
;  * Copyright 2021-2026 Marco Spedaletti (asimov@mclink.it)
;  *
;  * Licensed under the Apache License, Version 2.0 (the "License");
;  * you may not use this file eXcept in compliance with the License.
;  * You may obtain a copy of the License at
;  *
;  * http://www.apache.org/licenses/LICENSE-2.0
;  *
;  * Unless required by applicable law or agreed to in writing, software
;  * distributed under the License is distributed on an "AS IS" BASIS,
;  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either eXpress or implied.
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
;*                           STARTUP ROUTINE ON ATARI                          *
;*                                                                             *
;*                             by Marco Spedaletti                             *
;*                                                                             *
;* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *

@IF ATARIXL

ATARIXLPROCOSIN:
    LDA $D301
    ORA #$01
    STA $D301
    RTS

ATARIXLPROCOSOUT:
    LDA $D301
    AND #$FE
    STA $D301
    RTS

ATARIXLREQA: .BYTE $00
ATARIXLREQX: .BYTE $00

ATARIXLHANDLEIRQ:

    TAX
    JSR ATARIXLPROCOSIN

    LDA $FFF0, X
    STA ATARIXLJMPVECTOR+1
    LDA $FFF1, X
    STA ATARIXLJMPVECTOR+2

    LDA #>ATARIXLRETURNIRQ
    PHA
    LDA #<ATARIXLRETURNIRQ
    PHA

    CLI
    PHP

ATARIXLJMPVECTOR:
    JMP $FFFF

ATARIXLRETURNIRQ:

    JSR ATARIXLPROCOSOUT
    LDX ATARIXLREQX
    LDA ATARIXLREQA
    RTI

ATARIXLNMIIRQ:
    STA ATARIXLREQA
    STX ATARIXLREQX
    LDA #$0A
    JMP ATARIXLHANDLEIRQ

ATARIXLIRQIRQ:
    STA ATARIXLREQA
    STX ATARIXLREQX
    LDA #$0E
    JMP ATARIXLHANDLEIRQ

ATARIXLINSTCHARSET:
    LDX #$04
    LDY #$00
ATARIXLINSTCHARSETL1:
    JSR ATARIXLPROCOSIN
    LDA $E000,Y
    PHA
    JSR ATARIXLPROCOSOUT
    PLA
    STA $E000,Y
    INY
    BNE ATARIXLINSTCHARSETL1
    INC ATARIXLINSTCHARSETL1+5
    INC ATARIXLINSTCHARSETL1+13
    DEX
    BNE ATARIXLINSTCHARSETL1
    RTS

ATARIXLINSTALLIRQS:
    LDA #0
    STA $D40E
    SEI

    JSR ATARIXLPROCOSOUT

    LDA #<ATARIXLNMIIRQ
    STA $FFFA
    LDA #>ATARIXLNMIIRQ
    STA $FFFB

    LDA #<ATARIXLIRQIRQ
    STA $FFFE
    LDA #>ATARIXLIRQIRQ
    STA $FFFF

    JSR ATARIXLPROCOSIN

    JSR ATARIXLINSTCHARSET

	JSR ATARIXLPROCOSOUT

    CLI

    LDA #$40
    STA $D40E

    RTS

@ENDIF  

;-------------------------------------
; Now the routine that lets you get to
; the RAM that is under the OS.
; There are actually 2 memory areas
; present: 
;    4K at $C000 to $CFFF, 49152 to 53247
;   10K at $D800 to $FFFF, 55296 to 65535
;
; The last 6 bytes of the 10K area are not
; usable, since that is where the interrupt
; routines are located.  Therefore do not
; use any RAM above $FFF9 (65529) or you
; will crash the system.
;------------------------------------- 

ATARISTARTUP:

@IF ATARIXL

    JSR ATARIXLINSTALLIRQS

@ENDIF

@IF ticksPerSecondUsed && ( videoOutputStandard == VOS_NONE )

    LDA $D014
    AND #$0E
    CMP #$0E
    BEQ ATARINTSC

ATARIPAL:
    LDA #50
    STA TICKSPERSECOND
    JMP ATARISTARTUPDONE

ATARINTSC:
    LDA #60
    STA TICKSPERSECOND
    JMP ATARISTARTUPDONE

@ENDIF

ATARISTARTUPDONE:
@IF dataSegment
    LDA #<DATAFIRSTSEGMENT
    STA DATAPTR
    LDA #>DATAFIRSTSEGMENT
    STA DATAPTR+1
    LDY #0
    STY DATAPTRY
@ENDIF

@IF deployed.keyboard

    SEI

    LDA $0208
    STA OLDSVC0208+1
    LDA $0209
    STA OLDSVC0208+2    

    LDA #<VKEYDREPLACEMENT
    STA $0208
    LDA #>VKEYDREPLACEMENT
    STA $0209

    LDA OLDSVC0208      ; this read is needed to avoid peep-hole optimization

    CLI

@ENDIF

@IF deployed.serial && ! deployed.fujinet
    JSR SERIALINIT
@ENDIF
    RTS

WAITTIMER:
    LDA $14
WAITTIMERL1:
    CMP $14
    BEQ WAITTIMERL1
    DEX
    CPX #$FF
    BNE WAITTIMER
    DEY
    CPY #$FF
    BNE WAITTIMER
    RTS