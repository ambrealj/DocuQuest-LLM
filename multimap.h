#ifndef MULTIMAP_H
#define MULTIMAP_H

#include "provided.h"
#include <string>
#include <vector>
#include <algorithm>

class Multimap : public MultimapBase
{
public:
    class Iterator : public MultimapBase::IteratorBase
    {
    public:
        Iterator(const std::vector<std::string>* values);

        virtual ~Iterator();
        virtual bool next(std::string& value);
    private:
        const std::vector<std::string>* m_values;
        int m_index;
    };

    Multimap();
    virtual ~Multimap();

    virtual void put(const std::string& key, const std::string& value);
    virtual MultimapBase::IteratorBase* get(const std::string& key) const;
    virtual bool empty() const;
    virtual int size() const;

    Multimap(const Multimap&) = delete;
    Multimap& operator=(const Multimap&) = delete;

private:
    struct Node {
        std::string key;
        std::vector<std::string> values;
        Node* left;
        Node* right;

        Node(const std::string k, const std::string v)
            : key(k), values(1, v), left(nullptr), right(nullptr)
        {
            values.reserve(80);
        }

        ~Node()
        {
            values.clear();
            left = nullptr;
            right = nullptr;
        }
    };

    Node* m_root;
    int m_size; // total unique key/value pairs

    Node* find_node(const std::string& key) const;
    Node* insert_node(Node*& root, const std::string& key, const std::string& value, bool& add_new_pair);
    void delete_tree(Node* root);
};

#endif // MULTIMAP_H