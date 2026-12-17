#pragma once
#include <memory>
#include <cstdint>
struct HuffmanNode {
unsigned char ch;
uint64_t freq;
std::unique_ptr<HuffmanNode> left,right;
public :
HuffmanNode(unsigned char ch,uint64_t freq) : ch(ch),freq(freq) 
{
left = nullptr;right = nullptr;
}
HuffmanNode(uint64_t freq,std::unique_ptr<HuffmanNode> l,std::unique_ptr<HuffmanNode> r) : ch(0),freq(freq),left(std::move(l)),right(std::move(r)) 
{

}
bool isLeaf() const {
return (!left &&  !right);
}


};
