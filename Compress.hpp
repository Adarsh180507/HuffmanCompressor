#pragma once
#include <fstream>
#include "Huffman.hpp"
#include <iostream>
inline void compressFile(const std::string& inputPath,const std::string& outputPath){
std::ifstream file(inputPath,std::ios::binary);
if(!file) {
std::cout << "Please enter a valid file path." << "\n";
return;
}
uint64_t totalBytes = 0;
uint64_t freq[256] = {0};
char c;
while(file.get(c)) {
freq[static_cast<unsigned char>(c)]++;
totalBytes++;
}
auto root = buildTree(freq);
std::unordered_map<unsigned char,std::string> codes;
generateCode(root.get(),"",codes);

std::ofstream out(outputPath,std::ios::binary);
if(!out) {
std::cout << "Please enter a valid output path" << "\n";
return;
}
uint64_t ucount = 0;
for(int i = 0 ; i < 256;i++){
if(freq[i] > 0) ucount++;
}
out.write(reinterpret_cast<const char*>(&totalBytes),sizeof(totalBytes));

out.write(reinterpret_cast<const char*>(&ucount),sizeof(ucount));
for(int i = 0 ; i < 256;i++){

if(freq[i]>0){
unsigned char ch = static_cast<unsigned char>(i);

out.write(reinterpret_cast<const char*>(&ch),sizeof(ch));
out.write(reinterpret_cast<const char*>(&freq[i]),sizeof(freq[i]));
}
}
file.clear();
file.seekg(0);
unsigned char buffer = 0;
int bitCount = 0;
while(file.get(c)){
const std::string& code = codes[static_cast<unsigned char>(c)];
for(char bit : code){
buffer <<= 1;
if(bit == '1') buffer|=1;
bitCount++;
if(bitCount == 8){
out.put(static_cast<char>(buffer));
buffer = 0;
bitCount = 0;
}
}
}
if(bitCount > 0){
buffer <<= (8-bitCount);
out.put(static_cast<char>(buffer));
}
}


