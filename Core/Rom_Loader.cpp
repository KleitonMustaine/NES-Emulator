#include <stdio.h>
#include <stdint.h>
#include <cstdio>
#include <vector>
#include <iostream>

int load_rom(const char* path){

    FILE* file = std::fopen(path, "rb");
    if(!file){
        std::perror("erro ao abrir o arquivo");
        return 1;
    }

    std::fseek(file,0,SEEK_END);
    long filesize = std::ftell(file);
    std::rewind(file);

    std::vector<uint8_t> buffer(filesize);
    size_t bytesread = std::fread(buffer.data(),1,filesize,file);
    fclose(file);

    if(bytesread != static_cast<size_t>(filesize)){
        std::cerr <<"Nao foi possivel ler o arquivo completo\n";
        return 1;
    }
    if(filesize < 16){
        std::cerr <<"Arquivo muito pequeno pra ter Header iNES\n";
        
    }
    if(buffer[0] != 'N' || buffer[1] != 'E' || buffer[2] != 'S' || buffer[3] != 0x1A){
        std::cerr <<"Assinatura iNES invalida\n";
        return 1;
    }

    uint8_t prg_banks = buffer[4];
    uint8_t chr_banks = buffer[5];
    uint8_t flags6    = buffer[6];
    uint8_t flags7    = buffer[7];
    uint8_t mapper = (flags7 & 0xF0) | (flags6 >> 4);

    std::cout <<"PRG    :" << (int)prg_banks << "x 16KB\n";
    std::cout <<"CHR    :" << (int)chr_banks << "x 8KB\n";
    std::cout <<"Mapper :" << (int)mapper    << "\n";

    size_t offset = 16; //pula o header
    if(flags6 & 0x04) offset += 512; //pula o trainer

    size_t prg_size = prg_banks * 16384; // 2 * 16KB = 32KB
    size_t chr_size = chr_banks * 8192; // 1 * 8KB = 8KB

    std::vector<uint8_t> prg_rom( 
        buffer.begin() + offset,
        buffer.begin() + offset + prg_size);

    std::vector<uint8_t> chr_rom(
        buffer.begin() + offset + prg_size,
        buffer.begin() + offset + prg_size + chr_size);

    // vetor de RESET; 2 Bytes, little-endian, na posicao 0xFFFC-0x8000 = 0x7FFC da PRG
    uint16_t reset = prg_rom[0x7FFC] | (prg_rom[0x7FFD] << 8);
    std::printf("RESET vector: 0x%04X\n", reset);
    
    return 0;


}



