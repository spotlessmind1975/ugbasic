#ifndef __UGBASICEMBEDDEDS__
#define __UGBASICEMBEDDEDS__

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

/**
 * @brief Structure of embedded
 */ 
typedef struct _Embedded {

    int cpu_addressof_16bit;
    int cpu_and_16bit;
    int cpu_and_32bit;
    int cpu_and_8bit;
    int cpu_and_8bit_const;
    int cpu_beq;
    int cpu_bit_check_extended;
    int cpu_bit_inplace;
    int cpu_bits_to_string;
    int cpu_bneq;
    int cpu_busy_wait;
    int cpu_bveq;
    int cpu_bvneq;
    int cpu_call;
    int cpu_call_indirect;
    int cpu_combine_nibbles;
    int cpu_compare_16bit;
    int cpu_compare_32bit;
    int cpu_compare_8bit;
    int cpu_compare_and_branch_16bit;
    int cpu_compare_and_branch_16bit_const;
    int cpu_compare_and_branch_32bit_const;
    int cpu_compare_and_branch_8bit;
    int cpu_compare_and_branch_8bit_const;
    int cpu_compare_and_branch_char_const;
    int cpu_compare_memory;
    int cpu_compare_memory_size;
    int cpu_compare_nbit;
    int cpu_complement2_16bit;
    int cpu_complement2_32bit;
    int cpu_complement2_8bit;
    int cpu_convert_string_into_16bit;
    int cpu_ctoa;
    int cpu_dec;
    int cpu_dec_16bit;
    int cpu_dec_32bit;
    int cpu_dec_nbit;
    int cpu_di;
    int cpu_dsalloc;
    int cpu_dsalloc_size;
    int cpu_dsdefine;
    int cpu_dsdescriptor;
    int cpu_dsfree;
    int cpu_dsgc;
    int cpu_dsresize;
    int cpu_dsresize_size;
    int cpu_dswrite;
    int cpu_ei;
    int cpu_end;
    int cpu_fill;
    int cpu_fill_blocks;
    int cpu_fill_indirect;
    int cpu_flip;
    int cpu_greater_than_16bit;
    int cpu_greater_than_32bit;
    int cpu_greater_than_8bit;
    int cpu_greater_than_memory;
    int cpu_greater_than_memory_size;
    int cpu_greater_than_nbit;
    int cpu_halt;
    int cpu_hex_to_string;
    int cpu_inc;
    int cpu_inc_16bit;
    int cpu_inc_32bit;
    int cpu_inc_nbit;
    int cpu_jump;
    int cpu_jump_indirect;
    int cpu_label;
    int cpu_less_than_16bit;
    int cpu_less_than_16bit_const;
    int cpu_less_than_32bit;
    int cpu_less_than_32bit_const;
    int cpu_less_than_8bit;
    int cpu_less_than_8bit_const;
    int cpu_less_than_memory;
    int cpu_less_than_memory_size;
    int cpu_less_than_nbit;
    int cpu_less_than_nbit_const;
    int cpu_limit_16bit;
    int cpu_logical_and_8bit;
    int cpu_logical_not_8bit;
    int cpu_logical_or_8bit;
    int cpu_lowercase;
    int cpu_math_add_16bit;
    int cpu_math_add_16bit_const;
    int cpu_math_add_16bit_with_16bit;
    int cpu_math_add_16bit_with_8bit;
    int cpu_math_add_32bit;
    int cpu_math_add_32bit_const;
    int cpu_math_add_8bit;
    int cpu_math_add_8bit_const;
    int cpu_math_add_nbit;
    int cpu_math_add_nbit_const;
    int cpu_math_and_const_16bit;
    int cpu_math_and_const_32bit;
    int cpu_math_and_const_8bit;
    int cpu_math_complement_const_16bit;
    int cpu_math_complement_const_32bit;
    int cpu_math_complement_const_8bit;
    int cpu_math_div_16bit_to_16bit;
    int cpu_math_div_32bit_to_16bit;
    int cpu_math_div_8bit_to_8bit;
    int cpu_math_div_nbit_to_nbit;
    int cpu_math_div2_const_16bit;
    int cpu_math_div2_const_32bit;
    int cpu_math_div2_const_8bit;
    int cpu_math_div2_const_nbit;
    int cpu_math_double_16bit;
    int cpu_math_double_32bit;
    int cpu_math_double_8bit;
    int cpu_math_mul_16bit_to_32bit;
    int cpu_math_mul_8bit_to_16bit;
    int cpu_math_mul2_const_16bit;
    int cpu_math_mul2_const_32bit;
    int cpu_math_mul2_const_8bit;
    int cpu_math_mul2_const_nbit;
    int cpu_math_sub_16bit;
    int cpu_math_sub_16bit_with_8bit;
    int cpu_math_sub_32bit;
    int cpu_math_sub_8bit;
    int cpu_math_sub_nbit;
    int cpu_mem_move;
    int cpu_mem_move_direct;
    int cpu_mem_move_direct_indirect_size;
    int cpu_mem_move_direct_size;
    int cpu_mem_move_size;
    int cpu_move_16bit;
    int cpu_move_16bit_indirect;
    int cpu_move_16bit_indirect2;
    int cpu_move_16bit_indirect2_8bit;
    int cpu_move_32bit;
    int cpu_move_32bit_indirect;
    int cpu_move_32bit_indirect2;
    int cpu_move_8bit;
    int cpu_move_8bit_indirect;
    int cpu_move_8bit_indirect_with_offset;
    int cpu_move_8bit_indirect_with_offset2;
    int cpu_move_8bit_indirect2;
    int cpu_move_8bit_indirect2_16bit;
    int cpu_move_8bit_indirect2_8bit;
    int cpu_move_8bit_with_offset;
    int cpu_move_8bit_with_offset2;
    int cpu_msc1_uncompress;
    int cpu_not_16bit;
    int cpu_not_32bit;
    int cpu_not_8bit;
    int cpu_number_to_string;
    int cpu_or_16bit;
    int cpu_or_32bit;
    int cpu_or_8bit;
    int cpu_or_8bit_const;
    int cpu_peek;
    int cpu_poke;
    int cpu_pop;
    int cpu_random;
    int cpu_random_16bit;
    int cpu_random_32bit;
    int cpu_random_8bit;
    int cpu_return;
    int cpu_sqroot;
    int cpu_store_16bit;
    int cpu_store_32bit;
    int cpu_store_8bit;
    int cpu_store_8bit_with_offset;
    int cpu_store_8bit_with_offset2;
    int cpu_store_char;
    int cpu_string_sub;
    int cpu_swap_16bit;
    int cpu_swap_32bit;
    int cpu_swap_8bit;
    int cpu_uppercase;
    int cpu_xor_16bit;
    int cpu_xor_32bit;
    int cpu_xor_8bit;
    int cpu_ztoa;

} Embedded;

#endif
