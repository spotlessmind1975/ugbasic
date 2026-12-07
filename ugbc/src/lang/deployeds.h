#ifndef __UGBASICDEPLOYEDS__
#define __UGBASICDEPLOYEDS__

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

typedef struct _Deployed {

    Embedded embedded;
    
    int anticstartup;
    int anticvars;
    int audio1bitnoirq;
    int audio1startup;
    int ay8910startup;
    int ay8910vars;
    int back;
    int bank;
    int bar;
    int bitmap;
    int bitsToString;
    int blitimage;
    int c128zstartup;
    int c128zvars;
    int c128zvarsGraphic;
    int c6847bstartup;
    int c6847bvars;
    int c6847startup;
    int c6847vars;
    int center;
    int cgastartup;
    int cgavars;
    int cgavarsGraphic;
    int chain;
    int cls;
    int clsBox;
    int clsGraphic;
    int clsText;
    int colecovars;
    int console;
    int cpcstartup;
    int cpcvars;
    int cpcvarsGraphic;
    int cpuspeed;
    int create_path;
    int create_vector;
    int dcommon;
    int decrypter;
    int defdgr;
    int dload;
    int dojo;
    int dojo_fujinet;
    int dojo_fujinet_init;
    int doubleBuffer;
    int draw;
    int draw_string;
    int draw_tsb_string;
    int dsave;
    int dstring;
    int duff;
    int ef9345startup;
    int ef9345vars;
    int ef936xstartup;
    int ef936xvars;
    int ellipse;
    int encrypter;
    int fade;
    int fellipse;
    int flash;
    int flipimagex;
    int flipimagey;
    int font;
    int fp_c_times_bde;
    int fp_common;
    int fp_common_str;
    int fp_div24_24;
    int fp_div32_16;
    int fp_fast_abs;
    int fp_fast_add;
    int fp_fast_amean;
    int fp_fast_bg;
    int fp_fast_cmp;
    int fp_fast_cos;
    int fp_fast_div;
    int fp_fast_div_pow2;
    int fp_fast_from_16;
    int fp_fast_from_8;
    int fp_fast_geomean;
    int fp_fast_mod1;
    int fp_fast_mul;
    int fp_fast_neg;
    int fp_fast_pow10_lut;
    int fp_fast_sin;
    int fp_fast_sqr;
    int fp_fast_sub;
    int fp_fast_tan;
    int fp_fast_to_16;
    int fp_fast_to_8;
    int fp_fast_to_string;
    int fp_format_str;
    int fp_mov4;
    int fp_mul16;
    int fp_mul24;
    int fp_mul24_stack_based;
    int fp_mul4;
    int fp_pushpop;
    int fp_single_abs;
    int fp_single_add;
    int fp_single_amean;
    int fp_single_bgi;
    int fp_single_cmp;
    int fp_single_cos;
    int fp_single_div;
    int fp_single_from_16;
    int fp_single_from_8;
    int fp_single_geomean;
    int fp_single_horner_step;
    int fp_single_mod1;
    int fp_single_mul;
    int fp_single_mul24;
    int fp_single_mulpow2;
    int fp_single_mulu8_divpow2;
    int fp_single_neg;
    int fp_single_pow10_lut;
    int fp_single_sin;
    int fp_single_sqrt;
    int fp_single_sub;
    int fp_single_tan;
    int fp_single_to_16;
    int fp_single_to_8;
    int fp_single_to_string;
    int fp_single_vars;
    int fp_sqrt24_mant;
    int fp_sqrt32;
    int fp_vars;
    int fujinet;
    int gbvars;
    int getimage;
    int gimestartup;
    int gimevars;
    int gprint;
    int gtiapreproc;
    int gtiastartup;
    int gtiavars;
    int gtiavarsGraphic;
    int hex2bin;
    int irq;
    int joystick;
    int keyboard;
    int memorize;
    int msc1;
    int msc1_banked;
    int msprite;
    int msx1vars;
    int music;
    int numberToString;
    int paint;
    int pc128audio;
    int pccgavars;
    int pen;
    int play_samples;
    int play_string;
    int plot;
    int pokeystartup;
    int pokeyvars;
    int protothread;
    int put_tilemap;
    int putimage;
    int putimagecompiled;
    int putimageram;
    int putimageramrle;
    int putimagereu;
    int putmovie;
    int puttilemap;
    int random;
    int raster;
    int read_data_unsafe;
    int remember;
    int rotate_vector;
    int sc3000vars;
    int scancode;
    int screen;
    int scroll;
    int serial;
    int sg1000vars;
    int sidplayer;
    int sidstartup;
    int sidvars;
    int sliceimagecopy;
    int sliceimageextract;
    int sn76489startup;
    int sn76489startup2;
    int sn76489vars;
    int sprite;
    int sqr;
    int startup;
    int startup2;
    int syscall;
    int tedstartup;
    int tedvars;
    int tedvarsGraphic;
    int text_newline;
    int textCline;
    int textClineGraphic;
    int textEncodedAt;
    int textEncodedAtGraphic;
    int textEncodedAtGraphicRaw;
    int textEncodedAtText;
    int textEncodedAtTextRaw;
    int textHScroll;
    int textHScrollLine;
    int textHScrollScreen;
    int textVScrollScreen;
    int tiles;
    int timer;
    int tms9918startup;
    int tms9918vars;
    int tms9918varsGraphic;
    int travel_path;
    int vars;
    int vars2;
    int vbl;
    int vdcstartup;
    int vdcvars;
    int vdcvarsGraphic;
    int vdczstartup;
    int vdczvars;
    int vdczvarsGraphic;
    int vg5000vars;
    int vic1startup;
    int vic1vars;
    int vic2startup;
    int vic2vars;
    int vic2varsGraphic;
    int vic2zstartup;
    int vic2zvars;
    int vic2zvarsGraphic;
    int vScroll;
    int vScrollText;
    int vScrollTextDown;
    int vScrollTextUp;
    int vz200startup;
    int vz200vars;
    int wait_key_or_fire;
    int waittimer;
    int zxvars;
    
} Deployed;

#endif
