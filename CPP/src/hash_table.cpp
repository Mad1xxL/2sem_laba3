#include "hash_table.h"

#include "file_io.h"

using namespace std;

// Хеш-функции

unsigned int Hash1(const string& key) {
    unsigned int hash = 0;
    for (const char c : key) {
        hash = (hash * 31) + static_cast<unsigned char>(c);
    }
    return hash;
}

unsigned int Hash2(const string& key) {
    unsigned int hash = 2166136261U;
    for (const char c : key) {
        hash ^= static_cast<unsigned char>(c);
        hash *= 16777619U;
    }
    return hash;
}

// Общие методы всех хеш-таблиц

bool HashTable::Contains(const string& key) const {
    string value;
    return Find(key, value);
}

// Вывод вида {key1: value1, key2: value2}
string HashTable::ToString() const {
    Array keys;
    Array values;
    GetAll(keys, values);
    string result = "{";
    for (int i = 0; i < keys.Size(); i++) {
        if (i > 0) {
            result += ", ";
        }
        result += keys.Get(i) + ": " + values.Get(i);
    }
    return result + "}";
}

// В файл пишутся пары ключ-значение.
void HashTable::SaveBinary(const string& filename) const {
    Array keys;
    Array values;
    GetAll(keys, values);
    ofstream out = OpenForWrite(filename);
    WriteInt(out, keys.Size());
    for (int i = 0; i < keys.Size(); i++) {
        WriteString(out, keys.Get(i));
        WriteString(out, values.Get(i));
    }
}

void HashTable::LoadBinary(const string& filename) {
    ifstream in = OpenForRead(filename);
    Clear();
    const int count = ReadInt(in);
    for (int i = 0; i < count; i++) {
        const string key = ReadString(in);
        const string value = ReadString(in);
        Insert(key, value);
    }
}

// Текстовый файл: количество пар, потом для каждой пары две строки — ключ и значение
void HashTable::SaveText(const string& filename) const {
    Array keys;
    Array values;
    GetAll(keys, values);
    ofstream out = OpenForWrite(filename);
    out << keys.Size() << "\n";
    for (int i = 0; i < keys.Size(); i++) {
        out << keys.Get(i) << "\n" << values.Get(i) << "\n";
    }
}

void HashTable::LoadText(const string& filename) {
    ifstream in = OpenForRead(filename);
    Clear();
    const int count = ReadCount(in);
    for (int i = 0; i < count; i++) {
        const string key = ReadLine(in);
        const string value = ReadLine(in);
        Insert(key, value);
    }
}
