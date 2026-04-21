#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "provided.h"
#include <string>
#include <vector>
#include <algorithm>

class Tokenizer : public TokenizerBase
{
public:
    Tokenizer();
    virtual ~Tokenizer();
    virtual void tokenize(const std::string& input);
    virtual bool next(std::string& token);

private:
    std::vector<std::string> m_tokens;
    int m_index;

};

#endif // TOKENIZER_H
