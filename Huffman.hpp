#pragma once
#include "HuffmanNode.hpp"
#include <queue>
#include <vector>
#include <unordered_map>
#include <string>

//static_cast converts a value from one related type to another. The compiler checks at compile time that the conversion actually makes sense—if you try something nonsensical (like turning a std::string into an int), it refuses to compile.

// reinterpret_cast does not convert the value at all. Instead, it tells the compiler: "Don't touch the 0s and 1s in memory—just pretend this memory address holds a completely different type."



struct Compare {
bool operator()(const std::unique_ptr<HuffmanNode>& a,const std::unique_ptr<HuffmanNode>& b ) const {
return (a->freq > b->freq);
}
};

inline std::unique_ptr<HuffmanNode> buildTree(const uint64_t freq[256]){

std::priority_queue<std::unique_ptr<HuffmanNode>,std::vector<std::unique_ptr<HuffmanNode>>,Compare> pq;
for(int i = 0 ; i < 256;i++){
if(freq[i]>0){
pq.push(std::make_unique<HuffmanNode>(static_cast<unsigned char>(i),freq[i]));
}
}
if(pq.empty()) return nullptr;
while(pq.size() > 1){
auto left = std::move(const_cast<std::unique_ptr<HuffmanNode>&>(pq.top()));
pq.pop();
auto right = std::move(const_cast<std::unique_ptr<HuffmanNode>&>(pq.top()));
pq.pop();
uint64_t sum = left->freq + right->freq;
pq.push(std::make_unique<HuffmanNode>(sum,std::move(left),std::move(right)));
}
return std::move(const_cast<std::unique_ptr<HuffmanNode>&>(pq.top()));
}

inline void generateCode(const HuffmanNode* node,const std::string& code,std::unordered_map<unsigned char,std::string>& codes){

if(!node) return;
if(node->isLeaf()) {
codes[node->ch] = code.empty() ? "0" : code;
return;
}
generateCode(node->left.get(),code+'0',codes);
generateCode(node->right.get(),code + '1',codes);
}
