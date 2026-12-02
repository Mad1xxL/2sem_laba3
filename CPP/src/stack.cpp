#include "stack.h"

#include <stdexcept>

#include "array.h"
#include "file_io.h"

using namespace std;

Stack::Stack() : top_(nullptr), size_(0) {}

Stack::~Stack() {
    Clear();
}

void Stack::Push(const string& value) {
    Node* node = new Node{value, top_};
    top_ = node;
    size_++;
}

string Stack::Pop() {
    if (top_ == nullptr) {
        throw out_of_range("стек пуст");
    }
    const Node* old = top_;
    string removed = old->data;
    top_ = old->next;
    delete old;
    size_--;
    return removed;
}

string Stack::Peek() const {
    if (top_ == nullptr) {
        throw out_of_range("стек пуст");
    }
    return top_->data;
}

int Stack::Size() const {
    return size_;
}

void Stack::Clear() {
    while (top_ != nullptr) {
        Node* next = top_->next;
        delete top_;
        top_ = next;
    }
    size_ = 0;
}

// Вершина выводится первой: [3 | 2 | 1]
string Stack::ToString() const {
    string result = "[";
    for (const Node* cur = top_; cur != nullptr; cur = cur->next) {
        result += cur->data;
        if (cur->next != nullptr) {
            result += " | ";
        }
    }
    return result + "]";
}

// Работа с файлами

void Stack::SaveBinary(const string& filename) const {
    ofstream out = OpenForWrite(filename);
    WriteInt(out, size_);
    for (const Node* cur = top_; cur != nullptr; cur = cur->next) {
        WriteString(out, cur->data);
    }
}

// В файле элементы идут от вершины ко дну. Чтобы вершина снова оказалась
// наверху, сначала читаем всё в массив, а кладём в стек с конца массива
void Stack::LoadBinary(const string& filename) {
    ifstream in = OpenForRead(filename);
    Clear();
    const int count = ReadInt(in);
    Array items;
    for (int i = 0; i < count; i++) {
        items.PushBack(ReadString(in));
    }
    for (int i = count - 1; i >= 0; i--) {
        Push(items.Get(i));
    }
}

void Stack::SaveText(const string& filename) const {
    ofstream out = OpenForWrite(filename);
    out << size_ << "\n";
    for (const Node* cur = top_; cur != nullptr; cur = cur->next) {
        out << cur->data << "\n";
    }
}

void Stack::LoadText(const string& filename) {
    ifstream in = OpenForRead(filename);
    Clear();
    const int count = ReadCount(in);
    Array items;
    for (int i = 0; i < count; i++) {
        items.PushBack(ReadLine(in));
    }
    for (int i = count - 1; i >= 0; i--) {
        Push(items.Get(i));
    }
}
