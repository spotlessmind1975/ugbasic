#ifndef __UGBASICLANGUAGE__
#define __UGBASICLANGUAGE__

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

/*------------------------------------------------------------------------*/
/* AUXILIARY FUNCTIONS
/*------------------------------------------------------------------------*/

int check_datatype_limits(VariableType _type, int _value);
void define_implicit_array_if_needed(Environment *_Environment, char *_name);

/*------------------------------------------------------------------------*/
/* BANK MANAGEMENT
/*------------------------------------------------------------------------*/

int banks_any_used(Environment *_environment);
char *banks_get_address(Environment *_environment, int _bank);
Variable *banks_get_address_var(Environment *_environment, char *_bank);
int banks_get_default_resident(Environment *_environment, int _bank);
void banks_init(Environment *_environment);
void banks_init_extended(Environment *_environment, int *_allowed,
                         int _allowed_count, int _allowed_size);
int banks_store(Environment *_environment, Variable *_variable, int _resident,
                int _contiguous);
int banks_store_data(Environment *_environment, char *_data, int _size);

/*------------------------------------------------------------------------*/
/* COPPER LIST MANAGEMENT
/*------------------------------------------------------------------------*/

CopperList *copper_list_find(Environment *_environment, char *_name);

/*------------------------------------------------------------------------*/
/* SCREEN MODE MANAGEMENT
/*------------------------------------------------------------------------*/

ScreenMode *screen_mode_find_by_id(Environment *_environment, int _id);
ScreenMode *screen_mode_find_by_suggestion(Environment *_environment,
                                           int _bitmap, int _width, int _height,
                                           int _colors, int _tile_width,
                                           int _tile_height);
int screen_mode_selected_count(Environment *_environment);
void screen_mode_selected_reset(Environment *_environment);

/*------------------------------------------------------------------------*/
/* USER DEFINED TYPES
/*------------------------------------------------------------------------*/

Type *type_find(Environment *_environment, char *_name);

Field *field_find(Type *_type, char *_name);

#endif