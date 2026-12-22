#pragma once

#include <optional>
#include <string>
#include <vector>

enum class TokenType
{
  WD_public,  // public keyword
  WD_class,   // class keyword
  identfier,  // identfier
  SY_P_curly, // {
  WD_static,  // static keyword
  WD_void,    // void
  SY_P_pream, // (
  SY_C_pream, // )
  SY_dot,     // .
  SY_semi,    // ;
  SY_C_curly, // }
  int_lit,    // int lit (intger number)
  string_lit, // string text bewteen `"`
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
    std::vector<Token> tokens;
    std::string buf;
    while (peek().has_value())
    {
      if (std::isalpha(peek().value())) // keyword or identfier
      {
        buf.push_back(next());

        while (peek().has_value() && std::isalnum(peek().value()))
        {
          buf.push_back(next());
        }

        if (buf == "public")
        {
          tokens.push_back(Token{.type = TokenType::WD_public});
          buf.clear();
        }
        else if (buf == "class")
        {
          tokens.push_back(Token{.type = TokenType::WD_class});
          buf.clear();
        }
        else if (buf == "static")
        {
          tokens.push_back(Token{.type = TokenType::WD_static});
          buf.clear();
        }
        else if (buf == "void")
        {
          tokens.push_back(Token{.type = TokenType::WD_void});
          buf.clear();
        }
        else
        {
          tokens.push_back(Token{.value = buf, .type = TokenType::identfier});
          buf.clear();
        }
      }
      else if (std::isspace(peek().value()))
      {
        next();
      }
      else if (peek().value() == '"') // string
      {
        next();
        while (peek().value() != '"')
        {
          buf.push_back(next());
        }
        next();
        tokens.push_back(Token{.value = buf, .type = TokenType::string_lit});
      }
      else if (std::isdigit(peek().value())) // number
      {
        buf.push_back(next());

        while (peek().has_value() && std::isdigit(peek().value()))
        {
          buf.push_back(next());
        }

        tokens.push_back(Token{.value = buf, .type = TokenType::int_lit});
      }
      // symbols
      else if (peek().value() == '{')
      {
        tokens.push_back(Token{.type = TokenType::SY_P_curly});
        next();
      }
      else if (peek().value() == '(')
      {
        tokens.push_back(Token{.type = TokenType::SY_P_pream});
        next();
      }
      else if (peek().value() == '.')
      {
        tokens.push_back(Token{.type = TokenType::SY_dot});
        next();
      }
      else if (peek().value() == ')')
      {
        tokens.push_back(Token{.type = TokenType::SY_C_pream});
        next();
      }
      else if (peek().value() == ';')
      {
        tokens.push_back(Token{.type = TokenType::SY_semi});
        next();
      }
      else if (peek().value() == '}')
      {
        tokens.push_back(Token{.type = TokenType::SY_C_curly});
        next();
      }
    }

    return tokens;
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