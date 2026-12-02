#include "file_io.h"

#include <stdexcept>

using namespace std;

ofstream OpenForWrite(const string& filename) {
    ofstream out(filename, ios::binary);
    if (!out) {
        throw runtime_error("не удалось открыть файл " + filename);
    }
    return out;
}

ifstream OpenForRead(const string& filename) {
    ifstream in(filename, ios::binary);
    if (!in) {
        throw runtime_error("не удалось открыть файл " + filename);
    }
    return in;
}

// Бинарный формат

// Число записывается как есть: 4 байта из памяти
void WriteInt(ofstream& out, int value) {
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

int ReadInt(ifstream& in) {
    int value = 0;
    in.read(reinterpret_cast<char*>(&value), sizeof(value));
    if (!in) {
        throw runtime_error("файл повреждён: не хватает данных");
    }
    return value;
}

// Строка: сначала длина, потом символы
void WriteString(ofstream& out, const string& value) {
    WriteInt(out, static_cast<int>(value.size()));
    out.write(value.data(), static_cast<streamsize>(value.size()));
}

string ReadString(ifstream& in) {
    const int length = ReadInt(in);
    if (length < 0 || length > 1000000) {
        throw runtime_error("файл повреждён: неверная длина строки");
    }
    string value(length, ' ');
    in.read(value.data(), length);
    if (!in) {
        throw runtime_error("файл повреждён: не хватает данных");
    }
    return value;
}

// Текстовый формат

string ReadLine(ifstream& in) {
    string line;
    if (!getline(in, line)) {
        throw runtime_error("файл повреждён: строк меньше, чем указано");
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();  // файл мог быть сохранён в Windows
    }
    return line;
}

// Первая строка текстового файла — количество элементов
int ReadCount(ifstream& in) {
    const string line = ReadLine(in);
    int count = -1;
    try {
        count = stoi(line);
    } catch (const exception&) {
        count = -1;
    }
    if (count < 0) {
        throw runtime_error("файл повреждён: в первой строке должно быть количество");
    }
    return count;
}
