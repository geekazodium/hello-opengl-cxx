#include "input.hpp"
#include <iostream>

Input* instance;

void Input::init_instance(){
    instance = new(Input);
}

Input* Input::get_instance(){
    return instance;
}

Input::Input(){
    std::cout << "what\n";
}
