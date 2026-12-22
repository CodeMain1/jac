#pragma once

#include <optional>
#include <string>
#include <vector>

enum class TokenType
{
  WD_public
};

struct Token
{
  std::optional<std::string> value;
  TokenType type;
};

class Tokenizer
{
public:
  explicit inline Tokenizer(std::string &src) : m_src(std::move(src))
  {
  }

  inline std::vector<Token> tokenize()
  {
    
  }

private:
  const std::string m_src;
  int m_i = 0;

  [[nodiscard]] inline std::optional<char> peek(int a = 0)
  {
    if (m_i + a >= m_src.length())
    {
      return {};
    }
    else
    {
      return m_src.at(m_i + a);
    }
  }

  inline char next()
  {
    return m_src.at(m_i++);
  }
};