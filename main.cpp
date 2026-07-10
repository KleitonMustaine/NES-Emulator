#include <stdio.h>
#include <stdint.h>
#include <cstdio>
#include <vector>
#include <iostream>


int main(int argc, char** argv){

    if(argc < 2){
        std::cerr << "Uso: " << argv[0] << "<arquivo.nes>\n";
        return 1;
    }

    return load_rom(argv[1]);

}