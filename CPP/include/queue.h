#pragma once

#include <string>

class Queue {
public:
    Queue();
    ~Queue();

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void Push(const std::string& value);
    std::string Pop();          // забирает элемент из головы и возвращает его
    std::string Front() const;  // голова без удаления
    int Size() const;
    void Clear();
    std::string ToString() const;

    // Работа с файлами (элементы пишутся от головы к хвосту)
    void SaveBinary(const std::string& filename) const;
    void LoadBinary(const std::string& filename);
    void SaveText(const std::string& filename) const;
    void LoadText(const std::string& filename);

private:
    struct Node {
        std::string data;
        Node* next = nullptr;
    };

    Node* head_;
    Node* tail_;
    int size_;
};
