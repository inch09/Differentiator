#include <stdio.h>
#include <assert.h>
#include "calc_tree_functions.h"
#include "dsl.h"
#include "defines.h"
#include "general_func_tree.h"
#include "read_func.h"

char* s = NULL;
int p = 0;

tree_diff_node_t* get_G(const char* str);
tree_diff_node_t* get_E();
tree_diff_node_t*  get_T();
tree_diff_node_t*  get_P();
tree_diff_node_t*  get_N();
int syntax_err();

int main(){
    char str[35] = "31*(61+(31+8)/2)+1$";
    tree_diff_node_t* root = get_G(str);
    FILE* viz_file = fopen("viz_file.txt", "w");
    assert(viz_file);
    variable_arr arr ={};

    tree_viz(root, viz_file, &arr);
    fclose(viz_file);
    return 0;
}

tree_diff_node_t* get_G(const char* str){
    assert(str);
    s = (char*) str;
    p = 0;

    tree_diff_node_t* root = get_E();
    if(s[p] != '$'){
        syntax_err();
    }  
    p++;

    return root; 
}

tree_diff_node_t* get_E(){
    tree_diff_node_t* head_node = get_T();
    while(s[p] == '+' || s[p] == '-'){
        int op = s[p];
        p++;
        tree_diff_node_t* node = get_T();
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

tree_diff_node_t* get_T(){
    tree_diff_node_t* head_node = get_P();
    while(s[p] == '*' || s[p] == '/'){
        int op = s[p];
        p++;
        tree_diff_node_t* node = get_P();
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

tree_diff_node_t* get_P(){
    if(s[p] == '('){
        p++;
        tree_diff_node_t* node = get_E();
        assert(s[p] == ')');
        p++;
        return node;
    }
    else{
        return get_N();
    }
}

tree_diff_node_t* get_N(){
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

int syntax_err(){
    assert("syntax error in string" && "0");
    return 0;
}