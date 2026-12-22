#include <iostream>
#include <fstream>
#include <sstream>

#include "./tokenizer.hpp"

int main(int argc, char *argv[])
{
  if (argc != 2)
  {
    std::cerr << "Incorrect Usage. Correct Usage is " << std::endl;
    std::cerr << "jac <input.jac>" << std::endl;
  }

  std::string content;
  {
    std::fstream file(argv[1], std::ios::in);
    std::stringstream ss;
    ss << file.rdbuf();
    content = ss.str();
  }

  Tokenizer tokenizer(content);
  const std::vector<Token> tokens = tokenizer.tokenize();
  return 0;
}