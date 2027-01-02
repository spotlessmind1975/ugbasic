#ifndef __UGBASICTEST__
#define __UGBASICTEST__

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

#if defined(_TEST)

Environment *test_source_file(char *_source);
Environment *test_initialize_environment();
char *test_get_asm_file(Environment *_environment);
char *test_get_output_buffer(Environment *_environment);
void test_asm_file(char *_filename, char *_content);
void test_touch_file(char *_filename);
char *test_temp_name(char *_extension);
char *test_get_configuration_content(Environment *_environment);
char *test_write_file(char *_extension, char *_content);

int suite_utils();
int suite_embed_utils();
int suite_environment();
int suite_buffered();
int suite_compiler();
int suite_builder();
int suite_banks();
int suite_language();
int suite_option_dialect();
int suite_option_video_output();
int suite_file_storage();
int suite_peephole();
int suite_image_descriptor();
int suite_atlas_descriptor();

#endif

#endif
