#include "tokenizer.h"

#include <string>
#include <cctype>

Tokenizer::Tokenizer()
    : m_tokens({}), m_index(0)
{
    m_tokens.reserve(516);
}



Tokenizer::~Tokenizer()
{
    m_tokens.clear();
    //m_index = 0;
}

void Tokenizer::tokenize(const std::string& input)
{
    m_tokens.clear();
    m_index = 0;
    std::string temp_token;
    // m_tokens.reserve(516);
    for (size_t i = 0; i < input.size(); i++)
    {
        char c = input[i];
        if (std::isalpha(static_cast<unsigned char>(c)))
            temp_token.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
        else if (std::isdigit(static_cast<unsigned char>(c)))
            temp_token.push_back(c);
        else
        {
            if (!temp_token.empty())
            {
                m_tokens.push_back(temp_token);
                temp_token.clear();
            }
        }
    }
    if (!temp_token.empty()) m_tokens.push_back(temp_token);
}

bool Tokenizer::next(std::string& token)
{
    if (m_index >= m_tokens.size()) return false;
    token = m_tokens[m_index++];
    return true;
}