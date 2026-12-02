#pragma once

#include <string>

class CompleteBinaryTree {
public:
    CompleteBinaryTree();
    ~CompleteBinaryTree();

    CompleteBinaryTree(const CompleteBinaryTree&) = delete;
    CompleteBinaryTree& operator=(const CompleteBinaryTree&) = delete;

    // Добавление и удаление
    void Insert(int value);
    bool Remove(int value);
    void Clear();

    // Поиск и свойства
    bool Contains(int value) const;
    int Size() const;
    int Height() const;

    // Обходы и вывод
    std::string LevelOrder() const;  // в ширину, по уровням
    std::string InOrder() const;     
    std::string PreOrder() const;    
    std::string PostOrder() const;   
    std::string Draw() const;        

    // Работа с файлами (узлы пишутся по уровням)
    void SaveBinary(const std::string& filename) const;
    void LoadBinary(const std::string& filename);
    void SaveText(const std::string& filename) const;
    void LoadText(const std::string& filename);

private:
    struct Node {
        int data = 0;
        Node* left = nullptr;
        Node* right = nullptr;
    };

    int CollectLevels(Node** order) const;

    static void FreeNodes(Node* node);
    static void InOrder(const Node* node, std::string& result);
    static void PreOrder(const Node* node, std::string& result);
    static void PostOrder(const Node* node, std::string& result);
    static void DrawNode(const Node* node, const std::string& prefix, bool last, const std::string& side,
                         std::string& result);

    Node* root_;
    int size_;
};
