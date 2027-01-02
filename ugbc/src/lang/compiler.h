#ifndef __UGBASICCOMPILER__
#define __UGBASICCOMPILER__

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
/* ENVIRONMENT
/*------------------------------------------------------------------------*/

Environment *environment_create(void);
void environment_parse_command_line(Environment *_environment, int _argc,
                                    char *_argv[]);
void environment_setup_default(Environment *_environment);
void environment_setup_embedded(Environment *_environment);
void environment_setup_10liner(Environment *_environment);
void environment_setup_retrohack(Environment *_environment);
void environment_destroy(Environment *_environment, int _remove_files);

/*------------------------------------------------------------------------*/
/* BUFFERED OUTPUT
/*------------------------------------------------------------------------*/

void buffered_fprintf(Environment *_environment, FILE *_stream,
                      const char *_format, ...);
int buffered_fputs(Environment *_environment, const char *_string,
                   FILE *_stream);
size_t buffered_fwrite(Environment *_environment, void *_data, size_t _size,
                       size_t _count, FILE *_stream);
void buffered_output(Environment *_environment, FILE *_stream);
void buffered_pop_output(Environment *_environment);
void buffered_prepend_output(Environment *_environment);
void buffered_push_output(Environment *_environment);

/*------------------------------------------------------------------------*/
/* COMPILER
/*------------------------------------------------------------------------*/

void begin_compilation(Environment *_environment);
void target_banks_generate(Environment *_environment);
void target_console_calculate(Environment *_environment);
void target_console_calculate_vars(Environment *_environment);
int target_define_audio_check(Environment *_environment, int _value);
void target_finalization(Environment *_environment);
void target_initialization(Environment *_environment);
void target_linker_setup(Environment *_environment);
void target_peephole_optimizer(Environment *_environment);
void target_vars_emit_constant_integer(Environment *_environment, char *_name,
                                       int _value);
void target_vars_emit_constant_integer_relative(Environment *_environment,
                                                char *_name, char *_relative,
                                                int _value);
void target_vars_emit_strips(Environment *_environment, char *_name,
                             Strip *_strips);
void end_compilation(Environment *_environment);

/*------------------------------------------------------------------------*/
/* CODE GENERATION
/*------------------------------------------------------------------------*/

void vars_emit_constants(Environment *_environment);

/*------------------------------------------------------------------------*/
/* EMBEDDED LIBRARIES
/*------------------------------------------------------------------------*/

void setup_text_variables(Environment *_environment);    // untested
void finalize_text_variables(Environment *_environment); // untested

/*------------------------------------------------------------------------*/
/* IMAGE DECODING
/*------------------------------------------------------------------------*/

ImageDescriptor *image_descriptor_create(Environment *_environment,
                                         char *_filename, int _flags);

/*------------------------------------------------------------------------*/
/* 10 LINERS
/*------------------------------------------------------------------------*/

void shell_injection(Environment *_environment); // untested

/*------------------------------------------------------------------------*/
/* PEEPHOLE OPTIMIZER
/*------------------------------------------------------------------------*/

POBuffer po_buf_add(POBuffer _buf, char _c);
POBuffer po_buf_cat(POBuffer _buf, char *_string);
int po_buf_cmp(POBuffer _buf1, POBuffer _buf2);
POBuffer po_buf_cpy(POBuffer _buf, char *_string);
POBuffer po_buf_del(POBuffer _buf);
POBuffer po_buf_fgets(POBuffer _buf, FILE *_f);
int po_buf_is_hex(POBuffer _buf);
POBuffer po_buf_match(POBuffer _buf, const char *_pattern, ...);
POBuffer po_buf_new(int _size);
POBuffer po_buf_printf(POBuffer _buf, const char *_fmt, ...);
POBuffer po_buf_tmp(void *_key1, unsigned int _key2);
void po_buf_tmp_destroy(void *_key1);
POBuffer po_buf_vprintf(POBuffer _buf, const char *_fmt, va_list _ap);
int po_buf_strcmp(POBuffer _buf1, POBuffer _buf2);
int po_buf_trim(POBuffer _buf);

void po_var_init();
POVariable *po_var_lookup(char *_name);
POVariable *po_var_find(char *_name);
POVariable *po_var_register(char *_name);

/*------------------------------------------------------------------------*/
/* EXTERNAL FUNCTIONALITIES
/*------------------------------------------------------------------------*/

char *csv_read_file(Environment *_Environment, char *_filename,
                    VariableType _type, int *_size, int *_count);

/*------------------------------------------------------------------------*/
/* LEXER / PARSER
/*------------------------------------------------------------------------*/

int yylinenoget();                                          // untested
int yyerror(Environment *_ignored, const char *_message);   // untested
int yywarning(Environment *_ignored, const char *_message); // untested

ImageDescriptor *image_descriptor_flip_x(Environment *_environment,
                                         ImageDescriptor *_source);
ImageDescriptor *image_descriptor_flip_y(Environment *_environment,
                                         ImageDescriptor *_source);
ImageDescriptor *image_descriptor_roll_x_right(Environment *_environment,
                                               ImageDescriptor *_source);
ImageDescriptor *image_descriptor_roll_x_left(Environment *_environment,
                                              ImageDescriptor *_source);
ImageDescriptor *image_descriptor_roll_y_down(Environment *_environment,
                                              ImageDescriptor *_source);

AtlasDescriptor *atlas_descriptor_create(Environment *_environment,
                                         char *_filename, int _flags,
                                         int _image_origin_x,
                                         int _image_origin_y, int _frame_width,
                                         int _frame_height, int _frame_offset_x,
                                         int _frame_offset_y);

int file_get_size(Environment *_environment, char *_filename);
char *get_default_temporary_path();
char *find_last_path_separator(char *_path);
char *generate_storage_filename(Environment *_environment, char *_prefix,
                                char *_suffix, int _number);
int system_move_safe(Environment *_environment, char *_source,
                     char *_destination);
int system_remove_safe(Environment *_environment, char *_filename);

int show_troubleshooting_and_exit(Environment *_environment, int _argc,
                                  char *_argv[]);

//----------------------------------------------------------------------------
// Array
//----------------------------------------------------------------------------

void parser_array_init(Environment *_environment);
void parser_array_init_by(Environment *_environment,
                          ArrayReference *_array_reference);
void parser_array_index_symbolic(Environment *_environment, char *_index);
void parser_array_index_numeric(Environment *_environment, int _index);
void parser_array_cleanup(Environment *_environment);
ArrayReference *parser_array_retrieve(Environment *_environment);

//----------------------------------------------------------------------------
// Other
//----------------------------------------------------------------------------

Variable *parser_adapted_numeric(Environment *_environment, int _number);
Variable *parser_casted_numeric(Environment *_environment, VariableType _type,
                                int _number);
Variable *variable_by_constant(Environment *_environment, VariableType _type,
                               int _value);

Variable *variable_find(Variable *_first, char *_name);

#endif