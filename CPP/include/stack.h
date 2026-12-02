#pragma once

#include <string>

class Stack {
public:
    Stack();
    ~Stack();

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void Push(const std::string& value);
    std::string Pop();         // снимает вершину и возвращает её
    std::string Peek() const;  // вершина без удаления
    int Size() const;
    void Clear();
    std::string ToString() const;

    // Работа с файлами (элементы пишутся от вершины ко дну)
    void SaveBinary(const std::string& filename) const;
    void LoadBinary(const std::string& filename);
    void SaveText(const std::string& filename) const;
    void LoadText(const std::string& filename);

private:
    struct Node {
        std::string data;
        Node* next = nullptr;
    };

    Node* top_;
    int size_;
};
