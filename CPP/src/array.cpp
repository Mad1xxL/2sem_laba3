#include "array.h"

#include <stdexcept>

#include "file_io.h"

using namespace std;

Array::Array() : data_(new string[4]), size_(0), capacity_(4) {}

Array::~Array() {
    delete[] data_;
}

// Новый блок в 2 раза больше, старые элементы переносятся в него
void Array::Grow() {
    capacity_ *= 2;
    auto* newData = new string[capacity_];
    for (int i = 0; i < size_; i++) {
        newData[i] = data_[i];
    }
    delete[] data_;
    data_ = newData;
}

void Array::CheckIndex(int index) const {
    if (index < 0 || index >= size_) {
        throw out_of_range("индекс " + to_string(index) + " вне массива");
    }
}

// Добавление 

void Array::PushBack(const string& value) {
    if (size_ == capacity_) {
        Grow();
    }
    data_[size_] = value;
    size_++;
}

// Вставка по индексу
void Array::Insert(int index, const string& value) {
    if (index < 0 || index > size_) {
        throw out_of_range("индекс " + to_string(index) + " вне массива");
    }
    if (size_ == capacity_) {
        Grow();
    }
    for (int i = size_; i > index; i--) {
        data_[i] = data_[i - 1];
    }
    data_[index] = value;
    size_++;
}

// Чтение и поиск 

string Array::Get(int index) const {
    CheckIndex(index);
    return data_[index];
}

// Индекс первого вхождения или -1, если такого элемента нет
int Array::Find(const string& value) const {
    for (int i = 0; i < size_; i++) {
        if (data_[i] == value) {
            return i;
        }
    }
    return -1;
}

int Array::Size() const {
    return size_;
}

// Вывод вида [a, b, c]
string Array::ToString() const {
    string result = "[";
    for (int i = 0; i < size_; i++) {
        if (i > 0) {
            result += ", ";
        }
        result += data_[i];
    }
    return result + "]";
}

// Изменение и удаление 

void Array::Set(int index, const string& value) {
    CheckIndex(index);
    data_[index] = value;
}

// Удаление по индексу
string Array::Remove(int index) {
    CheckIndex(index);
    string removed = data_[index];
    for (int i = index; i < size_ - 1; i++) {
        data_[i] = data_[i + 1];
    }
    size_--;
    return removed;
}

void Array::Clear() {
    size_ = 0;
}

// Работа с файлами 

void Array::SaveBinary(const string& filename) const {
    ofstream out = OpenForWrite(filename);
    WriteInt(out, size_);
    for (int i = 0; i < size_; i++) {
        WriteString(out, data_[i]);
    }
}

void Array::LoadBinary(const string& filename) {
    ifstream in = OpenForRead(filename);
    Clear();
    const int count = ReadInt(in);
    for (int i = 0; i < count; i++) {
        PushBack(ReadString(in));
    }
}

void Array::SaveText(const string& filename) const {
    ofstream out = OpenForWrite(filename);
    out << size_ << "\n";
    for (int i = 0; i < size_; i++) {
        out << data_[i] << "\n";
    }
}

void Array::LoadText(const string& filename) {
    ifstream in = OpenForRead(filename);
    Clear();
    const int count = ReadCount(in);
    for (int i = 0; i < count; i++) {
        PushBack(ReadLine(in));
    }
}
