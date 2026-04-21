#include "agent.h"
#include "provided.h"
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>
#include <set>
#include <vector>

Agent::Agent(const IndexBase& index)
    : m_index(index), m_termsTemplate(), m_summarizeTemplate()
{
    // TODO: implement
}

Agent::~Agent()
{
    // TODO: implement
    // m_index=nullptr;
    m_termsTemplate.clear();
    m_summarizeTemplate.clear();
}

bool Agent::load_prompts(const std::string& terms_file, const std::string& summarize_file)
{
    std::string terms;
    std::string summarize;
    if (!read_file_to_string(terms_file, terms))
    {
        std::cerr << std::endl << "Agent load_prompts: cannot read terms file: please quit and try again " << terms_file << std::endl;
        return false;
    }
    if (!read_file_to_string(summarize_file, summarize))
    {
        std::cerr << "Agent load_prompts: cannot read summarize file:  please quit and try again " << summarize_file << std::endl;
        return false;
    }
    m_termsTemplate = terms;
    m_summarizeTemplate = summarize;
    //  std::cerr << m_termsTemplate << std::endl;
    //  std::cerr << m_summarizeTemplate << std::endl;
    return true;
}

bool Agent::query(const std::string& question, std::string& answer)
{
    answer.clear();
    if (m_termsTemplate.empty() || m_summarizeTemplate.empty())
    {
        std::cerr << "Prompts weren't loaded: " << std::endl;
        return false;
    }

    std::string termsPrompt = m_termsTemplate;
    replace_all(termsPrompt, "{query}", question);
    // std::cerr << "submitted prompt: " << std::endl;
    // std::cerr << termsPrompt << std::endl;

     // std::string termsResponse="gold earth discovered /n temple jade/n";
    std::string termsResponse;
    if (!query_llm("terms", termsPrompt, termsResponse))
    {
        std::cerr << "An LLM query failed: " << std::endl << termsResponse << std::endl;
        return false;
    }

    std::cout << " Search terms from LLM : " << std::endl;
    std::set<std::string> union_docs;

    // std::string my_response = "gold found \n gold discovered \n buried gold \n";
    std::istringstream iss(termsResponse);
    // std::istringstream iss(my_response);
    std::string line;


    while (std::getline(iss, line))
    {
        std::string tline = trim(line);
        if (tline.empty()) continue;
        TokenizerBase* tokenizer = create_tokenizer();
        tokenizer->tokenize(tline);
        std::vector<std::string> group;
        group.reserve(80);
        std::string tok;
        while (tokenizer->next(tok))
        {
            group.push_back(tok);
            std::cout << tok << " ";
        }
        delete tokenizer;
        std::cout << std::endl;
        std::vector<std::string> docs = m_index.query(group);

        //  std::cerr << tline << std::endl;
        for (const auto& d : docs)
        {

            union_docs.insert(d);
            //     std::cerr << d << std::endl;
        }
        //  std::cerr <<  std::endl;
    }

    if (union_docs.empty())
    {
        std::cerr << " No matching documents were found: " << std::endl;
        return false;
    }




    if (union_docs.empty())
    {
        std::cerr << "No matching documents were found : " << std::endl;

        return false;
    }


    int docs_needed = std::min<int>(10, union_docs.size());

    std::cout << std::endl << "Documents matching all search terms: " << std::endl;
    std::ostringstream docs_block;

    int count = 0;
    for (auto it_doc = union_docs.begin(); it_doc != union_docs.end() && count < docs_needed; ++it_doc, ++count)
    {
        std::cout << *it_doc << std::endl;
        std::string contents;

        if (!read_file_to_string(*it_doc, contents))
        {
            std::cerr << "warning: cannot open required document: " << *it_doc << std::endl;
            contents.clear();
        }
        docs_block << contents << "\n";

    }

    std::cout << std::endl << std::endl;


    std::string documents_concat = docs_block.str();

    std::string summarizePrompt = m_summarizeTemplate;
    replace_all(summarizePrompt, "{query}", question);
    replace_all(summarizePrompt, "{documents}", documents_concat);
    // std::cerr << std::endl << "summarizePrompt: " << std::endl << summarizePrompt << std::endl;


    std::string finalResponse;
    if (!query_llm("summarize", summarizePrompt, finalResponse))
    {
        std::cerr << std::endl << "An LLM query failed: " << std::endl << finalResponse << std::endl;
        return false;
    }
    //  std::cerr << "LLM final answer start: " << std::endl;
    //  std::cerr << finalResponse << std::endl;
    //  std::cerr << "LLM final answer END " << std::endl;
    answer = finalResponse;
    return true;
}

bool Agent::read_file_to_string(const std::string& filename, std::string& out) {
    // std::vector<std::string> files = get_filenames("");
    std::ifstream ifs(filename, std::ios::in | std::ios::binary);
    if (!ifs) return false;
    std::ostringstream oss;
    oss << ifs.rdbuf();
    out = oss.str();
    return true;
}

std::string Agent::trim(const std::string& s) {
    int a = 0;
    while (a < s.size() && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    if (a == s.size()) return std::string();
    int b = s.size() - 1;
    while (b > a && std::isspace(static_cast<unsigned char>(s[b]))) --b;
    return s.substr(a, b - a + 1);
}

void Agent::replace_all(std::string& s, const std::string& from, const std::string& to) {
    if (from.empty()) return;
    int pos = 0;
    while ((pos = s.find(from, pos)) != std::string::npos)
    {
        s.replace(pos, from.size(), to);
        pos += to.size();
    }
}


