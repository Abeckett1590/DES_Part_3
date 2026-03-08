#include "DES.h"
#include <bitset>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// The blocks has been padded and is already a vector of binary string
// The key and IV are also binary strings

string CBC_encryption(vector<string> blocks, string key, string IV) {
  
  string encrypted;
  string prevBlock = IV; //initialize previous block (C-1) to IV for the first block
  vector<string> keys = key_gen(key); //generate round keys from the main key
  
  for (size_t i = 0; i < blocks.size(); i++) { //cycle through blocks
    
    string block = blocks[i]; //for each block
    
    string CXORC1 = XOR(block, prevBlock, 64); //XOR with previous block (or IV for the first block)
    
    string encrypted_block = encryption(CXORC1, keys); //encrypt with DES
    
    encrypted += encrypted_block; //add to encrypted string
    prevBlock = encrypted_block; //update previous block to the current encrypted block for the next iteration

  }
  
  return encrypted;
}

string CBC_decryption(vector<string> blocks, string key, string IV) {
  string decrypted;
  string prevBlock = IV; //initializing previous block as IV for first iteration
  vector<string> keys = key_gen(key); //generating round keys

  for(size_t i = 0; i<blocks.size(); i++){ //cycle through blocks
    string block = blocks[i];
    string decBlock = decryption(block,keys); //use decrypt function on block first

    string PXORC1 = XOR(decBlock,prevBlock,64); //XOR with previous block/IV after decryption function
    decrypted+=PXORC1; //add plaintext block to decrypted text string

    prevBlock = block; //set prevBlock to current block for next iteration of loop
  }
  
  return decrypted;
}