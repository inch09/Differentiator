#include <stdio.h>
#include <assert.h>
#include "calc_tree_functions.h"
#include "dsl.h"
#include "defines.h"
#include "general_func_tree.h"
#include "read_func.h"

char* s = NULL;
int p = 0;

tree_diff_node_t* get_G(const char* str, variable_arr* arr_of_var);
tree_diff_node_t* get_E(variable_arr* arr_of_var);
tree_diff_node_t*  get_T(variable_arr* arr_of_var);
tree_diff_node_t*  get_P(variable_arr* arr_of_var);
tree_diff_node_t*  get_N(variable_arr* arr_of_var);
tree_diff_node_t* get_V(variable_arr* arr_of_var);
tree_diff_node_t* get_F(variable_arr* arr_of_var);

int syntax_err();

int main(){
    char str[35] = "31*(y+(sin(x)+8)/2)+1$";
    variable_arr arr_of_var = {};
    tree_diff_node_t* root = get_G(str, &arr_of_var);
    FILE* viz_file = fopen("viz_file.txt", "w");
    assert(viz_file);

    tree_viz(root, viz_file, &arr_of_var);
    fclose(viz_file);
    return 0;
}

tree_diff_node_t* get_G(const char* str, variable_arr* arr_of_var){
    assert(str);
    assert(arr_of_var); 
    s = (char*) str;
    p = 0;

    tree_diff_node_t* root = get_E(arr_of_var);
    if(s[p] != '$'){
        syntax_err();
    }  
    p++;

    return root; 
}

tree_diff_node_t* get_E(variable_arr* arr_of_var){
    assert(arr_of_var);
    tree_diff_node_t* head_node = get_T(arr_of_var);
    while(s[p] == '+' || s[p] == '-'){
        int op = s[p];
        p++;
        tree_diff_node_t* node = get_T(arr_of_var);
        if(op == '+'){
            tree_diff_node_t* add_node = _ADD();
            link_nodes(add_node, head_node, node);
            head_node = add_node;
        }
        else{
            tree_diff_node_t* sub_node = _SUB();
            link_nodes(sub_node, head_node, node);
            head_node = sub_node;
        } 
    } 
    return head_node;
}

tree_diff_node_t* get_T(variable_arr* arr_of_var){
    assert(arr_of_var);
    tree_diff_node_t* head_node = get_P(arr_of_var);
    while(s[p] == '*' || s[p] == '/'){
        int op = s[p];
        p++;
        tree_diff_node_t* node = get_P(arr_of_var);
        if(op == '*'){
            tree_diff_node_t* mul_node = _MUL();
            link_nodes(mul_node, head_node, node);
            head_node = mul_node;
        }
        else{
            tree_diff_node_t* div_node = _DIV();
            link_nodes(div_node, head_node, node);
            head_node = div_node;
        } 
    } 
    return head_node;
}

tree_diff_node_t* get_P(variable_arr* arr_of_var){
    assert(arr_of_var);
    if(s[p] == '('){
        p++;
        tree_diff_node_t* node = get_E(arr_of_var);
        assert(s[p] == ')');
        p++;
        return node;
    }
    else if((s[p] >= 'a' && s[p] <= 'z') || (s[p] >= 'A' && s[p] <= 'Z')){
        tree_diff_node_t* node = get_F(arr_of_var);
        if(node == NULL) return get_V(arr_of_var);
        return node;
    }
    else{
        return get_N(arr_of_var);
    }
}

tree_diff_node_t* get_N(variable_arr* arr_of_var){
    assert(arr_of_var);
    int val = 0;
    int num_of_trans = 0;
    while(s[p] >= '0' && s[p] <= '9'){
        val = val * 10 + s[p] - '0';
        p++; 
        num_of_trans++;
    }
    if(num_of_trans == 0){
        syntax_err();
    }

    tree_diff_node_t* node = _NUM(val);

    return node;
}


tree_diff_node_t* get_V(variable_arr* arr_of_var){
    assert(arr_of_var);
    const int start_max_len_var = 3;
    char* variable_name = (char*) calloc(start_max_len_var + 1, sizeof(char));
    assert(variable_name);
    
    int max_len_of_var = start_max_len_var;
    int ind_of_char = 0;
    while((s[p] >= 'a' && s[p] <= 'z') ||
          (s[p] >= 'A' && s[p] <= 'Z')){
        if(ind_of_char == max_len_of_var){
            char* new_ptr = (char*) realloc(variable_name, (max_len_of_var + 1 + start_max_len_var) * sizeof(char));
            assert(new_ptr);
            variable_name = new_ptr;
            max_len_of_var += start_max_len_var;
        }

        variable_name[ind_of_char] = s[p];
        p++; 
        ind_of_char++;
    }

    int code_of_var = -1;
    for(size_t i = 0; i < arr_of_var->num_of_vars; i++){
        if(strcmp((arr_of_var->arr)[i].name, variable_name) == 0){
            code_of_var = i;
            break;
        }
    }

    if(code_of_var >= 0) return _VAR(code_of_var);

    variable new_variable = {};
    new_variable.name = variable_name;

    variable* ptr = (variable*) realloc(arr_of_var->arr, (arr_of_var->num_of_vars + 1) * sizeof(variable));
    assert(ptr);
    arr_of_var->arr = ptr;
    arr_of_var->num_of_vars++;
    arr_of_var->arr[arr_of_var->num_of_vars - 1] = new_variable; 

    printf("NEW VARIABLE!\n");
    code_of_var = arr_of_var->num_of_vars - 1;

    return _VAR(code_of_var);
}

tree_diff_node_t* get_F(variable_arr* arr_of_var){
    assert(arr_of_var);
    const int start_pos = p;
    const char* arr_func[] = {"+", "-", "*", "/", "pow", "log", "sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg"};
    const int start_max_len_func = 10;
    char* func_name = (char*) calloc(start_max_len_func + 1, sizeof(char));
    assert(func_name);
    
    int max_len_of_func = start_max_len_func;
    int ind_of_char = 0;
    while((s[p] >= 'a' && s[p] <= 'z') ||
          (s[p] >= 'A' && s[p] <= 'Z')){
        if(ind_of_char == max_len_of_func){
            char* new_ptr = (char*) realloc(func_name, (max_len_of_func + 1 + start_max_len_func) * sizeof(char));
            assert(new_ptr);
            func_name = new_ptr;
            max_len_of_func += start_max_len_func;
        }

        func_name[ind_of_char] = s[p];
        p++; 
        ind_of_char++;
    }

    int code_of_func = -1;
    size_t count_func = sizeof(arr_func) / sizeof(arr_func[0]);
    for(size_t i = 0; i < count_func; i++){
        if(strcmp(arr_func[i], func_name) == 0){
            code_of_func = i;
            break;
        }
    }

    if(code_of_func >= 0){
        p++;// check '('
        tree_diff_node_t* op_node = _OP((type_of_operation) code_of_func);
        tree_diff_node_t* arg = get_E(arr_of_var);
        p++; // check ')'
        link_nodes(op_node, arg, NULL);
        return op_node;
    }

    p = start_pos;
    return NULL;
}

int syntax_err(){
    assert(strcmp("syntax error in string", "0") == 0);
    return 0;
}