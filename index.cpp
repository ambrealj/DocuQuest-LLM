#include "index.h"
#include "provided.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <unordered_set>

Index::Index()
    : m_map(create_multimap()), m_docs(0)
{

}

Index::~Index()
{

    delete m_map;
    // delete m_tokenizer;
}

int Index::build_index(const std::string& path)
{
    std::vector<std::string> files = get_filenames(path);
    /*
     delete m_map;
     m_map = create_multimap();
     */

    if (files.size() == 0)
    {
        std::cerr << "No files in this path:  " << std::endl;
        return 0;

    }

    int doc_file_size = m_docs;
    for (const auto& it_f : files)
    {
        add_doc(it_f);

    }

    std::cerr << "Index_size:  " << m_map->size() << std::endl;
    return m_docs - doc_file_size;

}

void Index::add_doc(const std::string& doc_file)
{
    std::ifstream ifs(doc_file, std::ios::in | std::ios::binary);
    if (!ifs) {
        std::cerr << "Index::add_doc: cannot open " << doc_file << std::endl;
        return;
    }
    std::ostringstream oss;
    oss << ifs.rdbuf();
    std::string content = oss.str();
    TokenizerBase* m_tokenizer = create_tokenizer();
    m_tokenizer->tokenize(content);
    std::string token;
    while (m_tokenizer->next(token))
    {

        MultimapBase::IteratorBase* it = m_map->get(token);
        bool already_present = false;
        if (it)
        {
            std::string existing;
            while (it->next(existing))  // go through the value vector
            {
                if (existing == doc_file)
                {
                    already_present = true;
                    break;
                }
            }
            delete it;
        }
        if (!already_present) m_map->put(token, doc_file);  // if no find token or not token-doc pair, then add to m_map;
    }

    m_docs++;
    delete m_tokenizer;
}

std::vector<std::string> Index::query(const std::vector<std::string>& terms) const
{
    std::vector<std::string> result{};

    if (terms.empty()) return result;

    std::vector<std::unordered_set<std::string>> docs_for_all_term;
    docs_for_all_term.reserve(80);  // it suppose to be about 20 terms group
    result.reserve(m_docs * 2);

    for (const auto& term : terms)
    {
        //  std::cerr << std::endl << "Term: " << term<<std::endl;
        MultimapBase::IteratorBase* it = m_map->get(term);
        if (!it) return {};
        std::unordered_set<std::string> docs_for_1_term;
        std::string doc;
        while (it->next(doc))
        {
            //    std::cerr << "doc " << doc << std::endl;
            docs_for_1_term.insert(doc);
        }
        delete it;
        if (docs_for_1_term.empty()) return {};
        docs_for_all_term.push_back(docs_for_1_term);
    }

    int best = 0;
    for (int i = 1; i < docs_for_all_term.size(); i++)
        if (docs_for_all_term[i].size() < docs_for_all_term[best].size()) best = i;

    const auto& base_set = docs_for_all_term[best];  //long doc list for one term
    for (const auto& doc : base_set)
    {
        bool in_all = true;
        for (int j = 0; j < docs_for_all_term.size(); j++)
        {
            if (j == best) continue;
            if (docs_for_all_term[j].find(doc) == docs_for_all_term[j].end()) //can not find doc name in other(j) doc list for other term
            {
                in_all = false;
                break;
            }
        }
        if (in_all) result.push_back(doc);
    }

    return result;
}