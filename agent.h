#ifndef AGENT_H
#define AGENT_H

#include "provided.h"
#include <string>
#include <vector>
#include <set>

class Agent : public AgentBase
{
public:
    Agent(const IndexBase& index);
    ~Agent();
    virtual bool load_prompts(const std::string& terms_file, const std::string& summarize_file);
    virtual bool query(const std::string& question, std::string& answer);

private:

    // TODO: add additional private members
    const IndexBase& m_index;
    std::string m_termsTemplate;
    std::string m_summarizeTemplate;

    bool read_file_to_string(const std::string& filename, std::string& out);
    std::string trim(const std::string& s);
    void replace_all(std::string& s, const std::string& from, const std::string& to);
};

#endif // AGENT_H


