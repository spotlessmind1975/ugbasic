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
/* BUFFERED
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
void end_compilation(Environment *_environment);
void target_finalization(Environment *_environment);
void target_initialization(Environment *_environment);
void target_peephole_optimizer(Environment *_environment);

/*------------------------------------------------------------------------*/
/* ASSEMBLER / LINKER
/*------------------------------------------------------------------------*/

/*------------------------------------------------------------------------*/
/* 10 LINERS
/*------------------------------------------------------------------------*/

void shell_injection(Environment *_environment); // untested

/*------------------------------------------------------------------------*/
/* LEXER / PARSER
/*------------------------------------------------------------------------*/

int yylinenoget();                                          // untested
int yyerror(Environment *_ignored, const char *_message);   // untested
int yywarning(Environment *_ignored, const char *_message); // untested

void target_linkage(Environment *_environment);
void target_finalize(Environment *_environment);
void target_cleanup(Environment *_environment);

void gameloop_cleanup(Environment *_environment);
void linker_cleanup(Environment *_environment);
void linker_setup(Environment *_environment);
void setup_text_variables(Environment *_environment);
void finalize_text_variables(Environment *_environment);
ScreenMode *find_screen_mode_by_suggestion(Environment *_environment,
                                           int _bitmap, int _width, int _height,
                                           int _colors, int _tile_width,
                                           int _tile_height);
ScreenMode *find_screen_mode_by_id(Environment *_environment, int _id);
int count_screen_mode_selected(Environment *_environment);
int reset_screen_mode_selected(Environment *_environment);
Bank *bank_find(Bank *_first, char *_name);

Type *type_find(Type *_first, char *_name);
Field *field_find(Type *_type, char *_name);

CopperList *find_copper_list(Environment *_environment, char *_name);
int check_datatype_limits(VariableType _type, int _value);

void define_implicit_array_if_needed(Environment *_Environment, char *_name);

int define_audio_target_check(Environment *_environment, int _value);

void console_calculate(Environment *_environment);
void console_calculate_vars(Environment *_environment);

void banks_init(Environment *_environment);
void banks_init_extended(Environment *_environment, int *_allowed,
                         int _allowed_count, int _allowed_size);
char *banks_get_address(Environment *_environment, int _bank);
Variable *banks_get_address_var(Environment *_environment, char *_bank);
int banks_store(Environment *_environment, Variable *_variable, int _resident,
                int _contiguous);
int banks_store_data(Environment *_environment, char *_data, int _size);
int banks_any_used(Environment *_environment);
void banks_generate(Environment *_environment);
int banks_get_default_resident(Environment *_environment, int _bank);

void vars_emit_constant_integer(Environment *_environment, char *_name,
                                int _value);
void vars_emit_constants(Environment *_environment);
void vars_emit_strips(Environment *_environment, char *_name, Strip *_strips);

char *file_read_csv(Environment *_Environment, char *_filename,
                    VariableType _type, int *_size, int *_count);

#define FUNCTION_STUB(t)                                                       \
  Variable *result = variable_temporary(_environment, t, "(stub)");            \
  return result;

POBuffer po_buf_del(POBuffer buf);
POBuffer po_buf_new(int size);
POBuffer po_buf_cat(POBuffer buf, char *string);
POBuffer po_buf_cpy(POBuffer buf, char *string);
POBuffer po_buf_add(POBuffer buf, char c);
POBuffer po_buf_vprintf(POBuffer buf, const char *fmt, va_list ap);
POBuffer po_buf_printf(POBuffer buf, const char *fmt, ...);
POBuffer po_buf_fgets(POBuffer buf, FILE *f);
int po_buf_trim(POBuffer buf);
int po_buf_cmp(POBuffer a, POBuffer b);
POBuffer tmp_buf(void *key1, unsigned int key2);
void tmp_buf_clr(void *key1);
POBuffer po_buf_match(POBuffer _buf, const char *_pattern, ...);
int po_buf_strcmp(POBuffer _s, POBuffer _t);
int po_buf_is_hex(POBuffer _s);

void po_var_init();
POVariable *po_var_register(char *_name);
POVariable *po_var_find(char *_name);
POVariable *po_var_lookup(char *_name);

#define TMP_BUF tmp_buf(__FILE__, __LINE__)
#define TMP_BUF_CLR tmp_buf_clr(__FILE__)

ImageDescriptor *image_descriptor_create(Environment *_environment,
                                         char *_filename, int _flags);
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