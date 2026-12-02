#pragma once

#include <string>

class DoublyList {
public:
    DoublyList();
    ~DoublyList();

    DoublyList(const DoublyList&) = delete;
    DoublyList& operator=(const DoublyList&) = delete;

    // Добавление
    void PushFront(const std::string& value);
    void PushBack(const std::string& value);
    bool InsertBefore(const std::string& target, const std::string& value);
    bool InsertAfter(const std::string& target, const std::string& value);

    // Удаление (методы возвращают удалённое значение)
    std::string PopFront();
    std::string PopBack();
    std::string RemoveBefore(const std::string& target);
    std::string RemoveAfter(const std::string& target);
    bool RemoveValue(const std::string& value);
    void Clear();

    // Чтение и поиск
    std::string Get(int index) const;
    int Find(const std::string& value) const;
    bool Contains(const std::string& value) const;
    int Size() const;
    std::string ToString() const;
    std::string ToStringReverse() const;

    // Работа с файлами
    void SaveBinary(const std::string& filename) const;
    void LoadBinary(const std::string& filename);
    void SaveText(const std::string& filename) const;
    void LoadText(const std::string& filename);

private:
    struct Node {
        std::string data;
        Node* prev = nullptr;
        Node* next = nullptr;
    };

    Node* FindNode(const std::string& value) const;
    void InsertBetween(Node* left, Node* right, const std::string& value);
    std::string DeleteNode(Node* node);

    Node* head_;
    Node* tail_;
    int size_;
};
