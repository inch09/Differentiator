#ifndef IN_ORDER_H
#define IN_ORDER_H

#include <stdio.h>
#include <assert.h>
#include "calc_tree_functions.h"
#include "dsl.h"
#include "defines.h"
#include "general_func_tree.h"
#include "read_func.h"

//-----------------------------------------------------------
struct str_context{
    const char* str;
    int pos;
};
//-----------------------------------------------------------
tree_diff_node_t* get_G (str_context* context, variable_arr* arr_of_var);
tree_diff_node_t* get_E (str_context* context, variable_arr* arr_of_var);
tree_diff_node_t* get_T (str_context* context, variable_arr* arr_of_var);
tree_diff_node_t* get_P (str_context* context, variable_arr* arr_of_var);
tree_diff_node_t* get_N (str_context* context, variable_arr* arr_of_var);
tree_diff_node_t* get_V (str_context* context, variable_arr* arr_of_var);
tree_diff_node_t* get_F (str_context* context, variable_arr* arr_of_var);
int word_is_func(const char* str);
bool word_is_unary_func(const char* str);
bool word_is_binary_func(const char* str);
tree_diff_node_t* get_UN_F(str_context* context, variable_arr* arr_of_var, type_of_operation op_type);
tree_diff_node_t* get_BIN_F(str_context* context, variable_arr* arr_of_var, type_of_operation op_type);
//-----------------------------------------------------------
int syntax_err();

#endif