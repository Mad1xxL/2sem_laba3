#include "hash_table.h"

using namespace std;

ChainHashTable::ChainHashTable() : buckets_(new Node*[8]()), capacity_(8), size_(0) {}

ChainHashTable::~ChainHashTable() {
    Clear();
    delete[] buckets_;
}

// Номер корзины для ключа
int ChainHashTable::Index(const string& key) const {
    return static_cast<int>(Hash1(key) % capacity_);
}

// Корзин становится в 2 раза больше, каждая пара переезжает в свою новую корзину
void ChainHashTable::Rehash() {
    Node* const* oldBuckets = buckets_;
    const int oldCapacity = capacity_;
    capacity_ *= 2;
    buckets_ = new Node*[capacity_]();  // () — все указатели равны nullptr

    for (int i = 0; i < oldCapacity; i++) {
        Node* cur = oldBuckets[i];
        while (cur != nullptr) {
            Node* next = cur->next;
            const int index = Index(cur->key);
            cur->next = buckets_[index];  // узел встаёт в начало новой цепочки
            buckets_[index] = cur;
            cur = next;
        }
    }
    delete[] oldBuckets;
}

void ChainHashTable::Insert(const string& key, const string& value) {
    const int index = Index(key);
    // Ключ уже есть — меняем значение
    for (Node* cur = buckets_[index]; cur != nullptr; cur = cur->next) {
        if (cur->key == key) {
            cur->value = value;
            return;
        }
    }
    // Новый ключ — в начало цепочки
    buckets_[index] = new Node{key, value, buckets_[index]};
    size_++;

    const double load = static_cast<double>(size_) / capacity_;
    if (load > 0.75) {
        Rehash();
    }
}

bool ChainHashTable::Find(const string& key, string& value) const {
    for (const Node* cur = buckets_[Index(key)]; cur != nullptr; cur = cur->next) {
        if (cur->key == key) {
            value = cur->value;
            return true;
        }
    }
    return false;
}

bool ChainHashTable::Remove(const string& key) {
    const int index = Index(key);
    Node* prev = nullptr;
    Node* cur = buckets_[index];
    while (cur != nullptr && cur->key != key) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) {
        return false;
    }
    if (prev == nullptr) {
        buckets_[index] = cur->next;  // удаляем первый узел цепочки
    } else {
        prev->next = cur->next;
    }
    delete cur;
    size_--;
    return true;
}

int ChainHashTable::Size() const {
    return size_;
}

void ChainHashTable::Clear() {
    for (int i = 0; i < capacity_; i++) {
        const Node* cur = buckets_[i];
        while (cur != nullptr) {
            const Node* next = cur->next;
            delete cur;
            cur = next;
        }
        buckets_[i] = nullptr;
    }
    size_ = 0;
}

void ChainHashTable::GetAll(Array& keys, Array& values) const {
    for (int i = 0; i < capacity_; i++) {
        for (const Node* cur = buckets_[i]; cur != nullptr; cur = cur->next) {
            keys.PushBack(cur->key);
            values.PushBack(cur->value);
        }
    }
}

int ChainHashTable::Capacity() const {
    return capacity_;
}
