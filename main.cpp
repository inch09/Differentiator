#include <stdio.h>
#include <assert.h>
#include <string.h>

#include "defines.h"
#include "dsl.h"
#include "general_func_tree.h"
#include "calc_tree_functions.h"
#include "read_func.h"
//----------------------------------------------------------------------------
int main(){

    FILE* viz_file = fopen("viz_file.txt", "w");
    assert(viz_file);
    FILE* file_with_deritative = fopen("file_with_deritative.txt", "w");
    assert(file_with_deritative);    
    FILE* formula_tex = fopen("formula.tex", "w");
    assert(formula_tex);
    FILE* pre_order = fopen("pre_order.txt", "r");
    assert(pre_order);

    variable_arr arr_of_var = {};
    arr_of_var.arr = (variable*) calloc(0, sizeof(variable));
    assert(arr_of_var.arr);
    arr_of_var.num_of_vars = 0;

    char* str_buf = create_str_buffer("pre_order.txt");
    tree_diff_node_t* pre_order_tree = parse_pre_order(str_buf, &arr_of_var);
    free(str_buf);

    tree_viz(pre_order_tree, viz_file, &arr_of_var);





    tree_diff_node_t* diff_tree = diff(pre_order_tree, &arr_of_var, "x");
    assert(diff_tree);

    simplify_tree(diff_tree);


    tree_viz(diff_tree, file_with_deritative, &arr_of_var);

    fprintf(formula_tex, "(");
    tex_viz_of_tree(pre_order_tree, formula_tex, &arr_of_var);
    fprintf(formula_tex, ")' = ");
    tex_viz_of_tree(diff_tree, formula_tex, &arr_of_var);

    //printf("%lf\n", calculate_subtree(diff_tree, sqrt(2)));

    delete_tree(pre_order_tree);
    delete_tree(diff_tree);

    free(arr_of_var.arr);

    fclose(pre_order);
    fclose(file_with_deritative);
    fclose(viz_file);
    fclose(formula_tex);
    return 0;
}
//----------------------------------------------------------------------------
