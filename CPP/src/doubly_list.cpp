#include "doubly_list.h"

#include <stdexcept>

#include "file_io.h"

using namespace std;

DoublyList::DoublyList() : head_(nullptr), tail_(nullptr), size_(0) {}

DoublyList::~DoublyList() {
    Clear();
}

// Внутренние помощники

DoublyList::Node* DoublyList::FindNode(const string& value) const {
    Node* cur = head_;
    while (cur != nullptr && cur->data != value) {
        cur = cur->next;
    }
    return cur;
}

// Новый узел между left и right
void DoublyList::InsertBetween(Node* left, Node* right, const string& value) {
    Node* node = new Node{value, left, right};
    if (left == nullptr) {
        head_ = node;
    } else {
        left->next = node;
    }
    if (right == nullptr) {
        tail_ = node;
    } else {
        right->prev = node;
    }
    size_++;
}

// Удаление узла
string DoublyList::DeleteNode(Node* node) {
    if (node->prev == nullptr) {
        head_ = node->next;
    } else {
        node->prev->next = node->next;
    }
    if (node->next == nullptr) {
        tail_ = node->prev;
    } else {
        node->next->prev = node->prev;
    }
    string removed = node->data;
    delete node;
    size_--;
    return removed;
}

// Добавление

void DoublyList::PushFront(const string& value) {
    InsertBetween(nullptr, head_, value);
}

void DoublyList::PushBack(const string& value) {
    InsertBetween(tail_, nullptr, value);
}

bool DoublyList::InsertBefore(const string& target, const string& value) {
    Node* node = FindNode(target);
    if (node == nullptr) {
        return false;
    }
    InsertBetween(node->prev, node, value);
    return true;
}

bool DoublyList::InsertAfter(const string& target, const string& value) {
    Node* node = FindNode(target);
    if (node == nullptr) {
        return false;
    }
    InsertBetween(node, node->next, value);
    return true;
}

// Удаление

string DoublyList::PopFront() {
    if (head_ == nullptr) {
        throw out_of_range("список пуст");
    }
    return DeleteNode(head_);
}

string DoublyList::PopBack() {
    if (tail_ == nullptr) {
        throw out_of_range("список пуст");
    }
    return DeleteNode(tail_);
}

string DoublyList::RemoveBefore(const string& target) {
    const Node* node = FindNode(target);
    if (node == nullptr || node->prev == nullptr) {
        throw out_of_range("перед " + target + " нет элемента");
    }
    return DeleteNode(node->prev);
}

string DoublyList::RemoveAfter(const string& target) {
    const Node* node = FindNode(target);
    if (node == nullptr || node->next == nullptr) {
        throw out_of_range("после " + target + " нет элемента");
    }
    return DeleteNode(node->next);
}

bool DoublyList::RemoveValue(const string& value) {
    Node* node = FindNode(value);
    if (node == nullptr) {
        return false;
    }
    DeleteNode(node);
    return true;
}

void DoublyList::Clear() {
    while (head_ != nullptr) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    tail_ = nullptr;
    size_ = 0;
}

// Чтение и поиск

string DoublyList::Get(int index) const {
    if (index < 0 || index >= size_) {
        throw out_of_range("индекс " + to_string(index) + " вне списка");
    }
    const Node* cur = head_;
    for (int i = 0; i < index; i++) {
        cur = cur->next;
    }
    return cur->data;
}

int DoublyList::Find(const string& value) const {
    int index = 0;
    for (const Node* cur = head_; cur != nullptr; cur = cur->next) {
        if (cur->data == value) {
            return index;
        }
        index++;
    }
    return -1;
}

bool DoublyList::Contains(const string& value) const {
    return FindNode(value) != nullptr;
}

int DoublyList::Size() const {
    return size_;
}

// Вывод вида [a <-> b <-> c]
string DoublyList::ToString() const {
    string result = "[";
    for (const Node* cur = head_; cur != nullptr; cur = cur->next) {
        result += cur->data;
        if (cur->next != nullptr) {
            result += " <-> ";
        }
    }
    return result + "]";
}

// Обратный порядок: идём с хвоста по ссылкам prev
string DoublyList::ToStringReverse() const {
    string result = "[";
    for (const Node* cur = tail_; cur != nullptr; cur = cur->prev) {
        result += cur->data;
        if (cur->prev != nullptr) {
            result += " <-> ";
        }
    }
    return result + "]";
}

// Работа с файлами

void DoublyList::SaveBinary(const string& filename) const {
    ofstream out = OpenForWrite(filename);
    WriteInt(out, size_);
    for (const Node* cur = head_; cur != nullptr; cur = cur->next) {
        WriteString(out, cur->data);
    }
}

void DoublyList::LoadBinary(const string& filename) {
    ifstream in = OpenForRead(filename);
    Clear();
    const int count = ReadInt(in);
    for (int i = 0; i < count; i++) {
        PushBack(ReadString(in));
    }
}

void DoublyList::SaveText(const string& filename) const {
    ofstream out = OpenForWrite(filename);
    out << size_ << "\n";
    for (const Node* cur = head_; cur != nullptr; cur = cur->next) {
        out << cur->data << "\n";
    }
}

void DoublyList::LoadText(const string& filename) {
    ifstream in = OpenForRead(filename);
    Clear();
    const int count = ReadCount(in);
    for (int i = 0; i < count; i++) {
        PushBack(ReadLine(in));
    }
}
