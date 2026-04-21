#include "multimap.h"
#include <vector>
#include <algorithm>

// Iterator
Multimap::Iterator::Iterator(const std::vector<std::string>* values)
    : m_values(values), m_index(0)
{
}

Multimap::Iterator::~Iterator()
{
    // delete m_values;
    m_values = nullptr;
}

bool Multimap::Iterator::next(std::string& value)
{
    if (m_values == nullptr || m_index >= m_values->size())
        return false;
    value = (*m_values)[m_index++];
    return true;
}

// Multimap
Multimap::Multimap()
    : m_root(nullptr), m_size(0)
{
}

Multimap::~Multimap()
{
    delete_tree(m_root);
    m_root = nullptr;
}

void Multimap::delete_tree(Node* root)
{
    if (!root) return;
    delete_tree(root->left);
    delete_tree(root->right);
    delete root;
}

Multimap::Node* Multimap::find_node(const std::string& key) const
{
    Node* node_pointer = m_root;
    while (node_pointer) {
        if (key == node_pointer->key) return node_pointer;
        else if (key < node_pointer->key) node_pointer = node_pointer->left;
        else if (key > node_pointer->key) node_pointer = node_pointer->right;
    }
    return nullptr;
}

Multimap::Node* Multimap::insert_node(Node*& root, const std::string& key, const std::string& value, bool& add_new_pair)
{
    if (root == nullptr)
    {
        root = new Node(key, value);
        add_new_pair = true;
        return root;
    }

    if (key == root->key)
    {
        auto& it_vec = root->values;
        if (std::find(it_vec.begin(), it_vec.end(), value) == it_vec.end())  //value is not in root->values
        {
            it_vec.push_back(value);
            add_new_pair = true;
        }
        else
        {
            add_new_pair = false;
        }
        return root;
    }
    else if (key < root->key)
    {
        return insert_node(root->left, key, value, add_new_pair);
    }
    else if (key > root->key)
    {
        return insert_node(root->right, key, value, add_new_pair);
    }
    else return nullptr;
}

void Multimap::put(const std::string& key, const std::string& value)
{
    bool insert_success = false;
    insert_node(m_root, key, value, insert_success);
    if (insert_success) m_size++;
}

MultimapBase::IteratorBase* Multimap::get(const std::string& key) const
{
    if (key.empty()) return nullptr;

    Node* n = find_node(key);
    if (n)
    {
        return new Iterator(&n->values);
    }
    else
    {
        return nullptr;
    }

}

bool Multimap::empty() const
{
    return m_size == 0;
}

int Multimap::size() const
{
    return m_size;
}