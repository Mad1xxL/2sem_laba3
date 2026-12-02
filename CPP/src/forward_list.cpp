#include "forward_list.h"

#include <stdexcept>

#include "file_io.h"

using namespace std;

ForwardList::ForwardList() : head_(nullptr), tail_(nullptr), size_(0) {}

ForwardList::~ForwardList() {
    Clear();
}

// Внутренние помощники

// Узел с нужным значением или nullptr
ForwardList::Node* ForwardList::FindNode(const string& value) const {
    Node* cur = head_;
    while (cur != nullptr && cur->data != value) {
        cur = cur->next;
    }
    return cur;
}

// Предыдущий узел. Ссылок назад нет, поэтому идём с головы 
ForwardList::Node* ForwardList::FindPrev(const Node* node) const {
    if (node == head_) {
        return nullptr;
    }
    Node* cur = head_;
    while (cur->next != node) {
        cur = cur->next;
    }
    return cur;
}

// Удаляет узел из списка и возвращает его значение
string ForwardList::DeleteNode(Node* node) {
    Node* prev = FindPrev(node);
    if (prev == nullptr) {
        head_ = node->next;
    } else {
        prev->next = node->next;
    }
    if (node == tail_) {
        tail_ = prev;
    }
    string removed = node->data;
    delete node;
    size_--;
    return removed;
}

// Добавление

void ForwardList::PushFront(const string& value) {
    Node* node = new Node{value, head_};
    head_ = node;
    if (tail_ == nullptr) {
        tail_ = node;
    }
    size_++;
}

void ForwardList::PushBack(const string& value) {
    Node* node = new Node{value, nullptr};
    if (tail_ == nullptr) {
        head_ = node;
    } else {
        tail_->next = node;
    }
    tail_ = node;
    size_++;
}

bool ForwardList::InsertBefore(const string& target, const string& value) {
    Node* node = FindNode(target);
    if (node == nullptr) {
        return false;
    }
    Node* prev = FindPrev(node);
    if (prev == nullptr) {
        PushFront(value);
    } else {
        prev->next = new Node{value, node};
        size_++;
    }
    return true;
}

bool ForwardList::InsertAfter(const string& target, const string& value) {
    Node* node = FindNode(target);
    if (node == nullptr) {
        return false;
    }
    if (node == tail_) {
        PushBack(value);
    } else {
        node->next = new Node{value, node->next};
        size_++;
    }
    return true;
}

// Удаление

string ForwardList::PopFront() {
    if (head_ == nullptr) {
        throw out_of_range("список пуст");
    }
    return DeleteNode(head_);
}

string ForwardList::PopBack() {
    if (tail_ == nullptr) {
        throw out_of_range("список пуст");
    }
    return DeleteNode(tail_);
}

string ForwardList::RemoveBefore(const string& target) {
    const Node* node = FindNode(target);
    if (node == nullptr || node == head_) {
        throw out_of_range("перед " + target + " нет элемента");
    }
    return DeleteNode(FindPrev(node));
}

string ForwardList::RemoveAfter(const string& target) {
    const Node* node = FindNode(target);
    if (node == nullptr || node->next == nullptr) {
        throw out_of_range("после " + target + " нет элемента");
    }
    return DeleteNode(node->next);
}

bool ForwardList::RemoveValue(const string& value) {
    Node* node = FindNode(value);
    if (node == nullptr) {
        return false;
    }
    DeleteNode(node);
    return true;
}

void ForwardList::Clear() {
    while (head_ != nullptr) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    tail_ = nullptr;
    size_ = 0;
}

// Чтение и поиск

string ForwardList::Get(int index) const {
    if (index < 0 || index >= size_) {
        throw out_of_range("индекс " + to_string(index) + " вне списка");
    }
    const Node* cur = head_;
    for (int i = 0; i < index; i++) {
        cur = cur->next;
    }
    return cur->data;
}

// Индекс первого вхождения или -1
int ForwardList::Find(const string& value) const {
    int index = 0;
    for (const Node* cur = head_; cur != nullptr; cur = cur->next) {
        if (cur->data == value) {
            return index;
        }
        index++;
    }
    return -1;
}

bool ForwardList::Contains(const string& value) const {
    return FindNode(value) != nullptr;
}

int ForwardList::Size() const {
    return size_;
}

// Вывод вида [a -> b -> c]
string ForwardList::ToString() const {
    string result = "[";
    for (const Node* cur = head_; cur != nullptr; cur = cur->next) {
        result += cur->data;
        if (cur->next != nullptr) {
            result += " -> ";
        }
    }
    return result + "]";
}

// Работа с файлами

void ForwardList::SaveBinary(const string& filename) const {
    ofstream out = OpenForWrite(filename);
    WriteInt(out, size_);
    for (const Node* cur = head_; cur != nullptr; cur = cur->next) {
        WriteString(out, cur->data);
    }
}

void ForwardList::LoadBinary(const string& filename) {
    ifstream in = OpenForRead(filename);
    Clear();
    const int count = ReadInt(in);
    for (int i = 0; i < count; i++) {
        PushBack(ReadString(in));
    }
}

void ForwardList::SaveText(const string& filename) const {
    ofstream out = OpenForWrite(filename);
    out << size_ << "\n";
    for (const Node* cur = head_; cur != nullptr; cur = cur->next) {
        out << cur->data << "\n";
    }
}

void ForwardList::LoadText(const string& filename) {
    ifstream in = OpenForRead(filename);
    Clear();
    const int count = ReadCount(in);
    for (int i = 0; i < count; i++) {
        PushBack(ReadLine(in));
    }
}
