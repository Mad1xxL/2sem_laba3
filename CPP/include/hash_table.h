#pragma once

#include <string>

#include "array.h"

// Две разные хеш-функции для строк (кукушке нужны именно две)
unsigned int Hash1(const std::string& key);  // полиномиальная: h = h * 31 + символ
unsigned int Hash2(const std::string& key);  // FNV-1a: h = (h ^ символ) * 16777619

class HashTable {
public:
    HashTable() = default;
    virtual ~HashTable() = default;

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    // Реализуются в наследниках
    virtual void Insert(const std::string& key, const std::string& value) = 0;
    virtual bool Find(const std::string& key, std::string& value) const = 0;
    virtual bool Remove(const std::string& key) = 0;
    virtual int Size() const = 0;
    virtual void Clear() = 0;
    virtual void GetAll(Array& keys, Array& values) const = 0;  // все пары

    // Общие для всех таблиц
    bool Contains(const std::string& key) const;
    std::string ToString() const;
    void SaveBinary(const std::string& filename) const;
    void LoadBinary(const std::string& filename);
    void SaveText(const std::string& filename) const;
    void LoadText(const std::string& filename);
};

// Метод цепочек
class ChainHashTable final : public HashTable {
public:
    ChainHashTable();
    ~ChainHashTable() override;

    ChainHashTable(const ChainHashTable&) = delete;
    ChainHashTable& operator=(const ChainHashTable&) = delete;

    void Insert(const std::string& key, const std::string& value) override;
    bool Find(const std::string& key, std::string& value) const override;
    bool Remove(const std::string& key) override;
    int Size() const override;
    void Clear() override;
    void GetAll(Array& keys, Array& values) const override;

    int Capacity() const;  // количество корзин

private:
    struct Node {
        std::string key;
        std::string value;
        Node* next = nullptr;
    };

    int Index(const std::string& key) const;
    void Rehash();

    Node** buckets_;  // массив указателей на начала цепочек
    int capacity_;    // количество корзин
    int size_;        // количество пар
};

// Хеширование кукушки: две таблицы и две хеш-функции.
class CuckooHashTable final : public HashTable {
public:
    CuckooHashTable();
    ~CuckooHashTable() override;

    CuckooHashTable(const CuckooHashTable&) = delete;
    CuckooHashTable& operator=(const CuckooHashTable&) = delete;

    void Insert(const std::string& key, const std::string& value) override;
    bool Find(const std::string& key, std::string& value) const override;
    bool Remove(const std::string& key) override;
    int Size() const override;
    void Clear() override;
    void GetAll(Array& keys, Array& values) const override;

    int Capacity() const;  // размер каждой из двух таблиц

private:
    struct Cell {
        std::string key;
        std::string value;
        bool used = false;  // занята ли ячейка
    };

    int Index1(const std::string& key) const;
    int Index2(const std::string& key) const;
    void Rehash(int newCapacity);

    Cell* table1_;
    Cell* table2_;
    int capacity_;  // размер каждой таблицы
    int size_;      // количество пар
};
