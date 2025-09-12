#include <string>
#include <vector>
#include <iostream>
#include <sstream>

#include "ulliststr.h"

//Use this file to test your ulliststr implementation before running the test suite

int main(int argc, char* argv[]){
  ULListStr dat;

  dat.pop_front();
  dat.pop_back(); //tests pop on empty

  dat.push_back("!"); //test push and pop back on empty
  for (size_t i = 0; i < dat.size(); ++i) {
    std::cout << dat.get(i) << " ";
  }
  dat.pop_back();
  for (size_t i = 0; i < dat.size(); ++i) {
    std::cout << dat.get(i) << " ";
  }

  dat.push_front("@"); //test push and pop front on empty
  for (size_t i = 0; i < dat.size(); ++i) {
    std::cout << dat.get(i) << " ";
  }
  dat.pop_front();
  for (size_t i = 0; i < dat.size(); ++i) {
    std::cout << dat.get(i) << " ";
  }
  

  std::cout << "HERE" << std::endl;
  dat.push_front(std::string(0, 'Z')); //this should test if the push front works on empty cases
  std::cout << "push_front empty list " << dat.get(0) << std::endl;

  // Push a few items, try to get it to overlap
  for (int i = 0; i < 25; ++i) {
    dat.push_back(std::to_string(i));
  }

  std::cout << "after push_back loop:" << std::endl;
  std::cout << " front(): " << dat.front() << std::endl;  // expect "0", now expect "Z" from push_front on exmpty list
  std::cout << " back():  " << dat.back()  << std::endl;  // expect "24"

  for (int i = 0; i < 10; ++i) {
    char c = 'A' + i;                     
    dat.push_front(std::string(1, c));    
  }

  std::cout << "after push_front loop:" << std::endl;
  std::cout << " front(): " << dat.front() << std::endl;  // expec "J"
  std::cout << " back():  " << dat.back()  << std::endl;  // still "24"
  // Print size and contents
  std::cout << "size: " << dat.size() << "\n";
  std::cout << "contents: ";
  for (size_t i = 0; i < dat.size(); ++i) {
    std::cout << dat.get(i) << " ";
  }

  size_t valLoc = 12;
  std::string val = dat.get(valLoc);
  std::cout << val << std::endl; //expect 2

  while (dat.size() > 1) { //gets down to one element
    dat.pop_front();
  }
  for (size_t i = 0; i < dat.size(); ++i) {
    std::cout << dat.get(i) << " ";
  }

  dat.pop_front(); //test to delete the empty node
  std::cout << "Deleted popfront" << std::endl;
  for (size_t i = 0; i < dat.size(); ++i) {
    std::cout << dat.get(i) << " ";
  }

  dat.push_back("1");
  dat.push_back("2");
  dat.pop_back(); //leave one
  dat.pop_back(); //should delete the node since its empty
  std::cout << "deleted popback" << std::endl;
  for (size_t i = 0; i < dat.size(); ++i) {
    std::cout << dat.get(i) << " ";
  }


}
