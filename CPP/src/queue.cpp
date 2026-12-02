#include "queue.h"

#include <stdexcept>

#include "file_io.h"

using namespace std;

Queue::Queue() : head_(nullptr), tail_(nullptr), size_(0) {}

Queue::~Queue() {
    Clear();
}

void Queue::Push(const string& value) {
    Node* node = new Node{value, nullptr};
    if (tail_ == nullptr) {
        head_ = node;
    } else {
        tail_->next = node;
    }
    tail_ = node;
    size_++;
}

string Queue::Pop() {
    if (head_ == nullptr) {
        throw out_of_range("очередь пуста");
    }
    const Node* old = head_;
    string removed = old->data;
    head_ = old->next;
    if (head_ == nullptr) {
        tail_ = nullptr;  // очередь опустела
    }
    delete old;
    size_--;
    return removed;
}

string Queue::Front() const {
    if (head_ == nullptr) {
        throw out_of_range("очередь пуста");
    }
    return head_->data;
}

int Queue::Size() const {
    return size_;
}

void Queue::Clear() {
    while (head_ != nullptr) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    tail_ = nullptr;
    size_ = 0;
}

// Голова выводится первой: [1, 2, 3]
string Queue::ToString() const {
    string result = "[";
    for (const Node* cur = head_; cur != nullptr; cur = cur->next) {
        result += cur->data;
        if (cur->next != nullptr) {
            result += ", ";
        }
    }
    return result + "]";
}

// Работа с файлами

void Queue::SaveBinary(const string& filename) const {
    ofstream out = OpenForWrite(filename);
    WriteInt(out, size_);
    for (const Node* cur = head_; cur != nullptr; cur = cur->next) {
        WriteString(out, cur->data);
    }
}

void Queue::LoadBinary(const string& filename) {
    ifstream in = OpenForRead(filename);
    Clear();
    const int count = ReadInt(in);
    for (int i = 0; i < count; i++) {
        Push(ReadString(in));
    }
}

void Queue::SaveText(const string& filename) const {
    ofstream out = OpenForWrite(filename);
    out << size_ << "\n";
    for (const Node* cur = head_; cur != nullptr; cur = cur->next) {
        out << cur->data << "\n";
    }
}

void Queue::LoadText(const string& filename) {
    ifstream in = OpenForRead(filename);
    Clear();
    const int count = ReadCount(in);
    for (int i = 0; i < count; i++) {
        Push(ReadLine(in));
    }
}
