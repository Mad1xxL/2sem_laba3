#include <utility>

#include "hash_table.h"

using namespace std;

namespace {
const int kMaxKicks = 32;  // после стольких выталкиваний подряд считаем, что зациклились
}

CuckooHashTable::CuckooHashTable() : table1_(new Cell[8]), table2_(new Cell[8]), capacity_(8), size_(0) {}

CuckooHashTable::~CuckooHashTable() {
    delete[] table1_;
    delete[] table2_;
}

int CuckooHashTable::Index1(const string& key) const {
    return static_cast<int>(Hash1(key) % capacity_);
}

int CuckooHashTable::Index2(const string& key) const {
    return static_cast<int>(Hash2(key) % capacity_);
}

// Новые таблицы размера newCapacity, все пары вставляются в них заново
void CuckooHashTable::Rehash(int newCapacity) {
    const Cell* old1 = table1_;
    const Cell* old2 = table2_;
    const int oldCapacity = capacity_;

    capacity_ = newCapacity;
    table1_ = new Cell[capacity_];
    table2_ = new Cell[capacity_];
    size_ = 0;

    for (int i = 0; i < oldCapacity; i++) {
        if (old1[i].used) {
            Insert(old1[i].key, old1[i].value);
        }
        if (old2[i].used) {
            Insert(old2[i].key, old2[i].value);
        }
    }
    delete[] old1;
    delete[] old2;
}

void CuckooHashTable::Insert(const string& key, const string& value) {
    // 1. Ключ уже есть — меняем значение
    Cell& cell1 = table1_[Index1(key)];
    if (cell1.used && cell1.key == key) {
        cell1.value = value;
        return;
    }
    Cell& cell2 = table2_[Index2(key)];
    if (cell2.used && cell2.key == key) {
        cell2.value = value;
        return;
    }

    // 2. Занято больше 40% всех ячеек — увеличиваем таблицы заранее,
    //    иначе выталкивания будут часто зацикливаться
    const double load = static_cast<double>(size_ + 1) / (2 * capacity_);
    if (load > 0.4) {
        Rehash(capacity_ * 2);
    }

    // 3. Вставка с выталкиванием
    string curKey = key;
    string curValue = value;
    for (int kick = 0; kick < kMaxKicks; kick++) {
        Cell& place1 = table1_[Index1(curKey)];
        if (!place1.used) {
            place1 = Cell{curKey, curValue, true};
            size_++;
            return;
        }
        // Место в первой таблице занято: забираем его, а старый ключ
        // становится текущим и пойдёт во вторую таблицу
        swap(curKey, place1.key);
        swap(curValue, place1.value);

        Cell& place2 = table2_[Index2(curKey)];
        if (!place2.used) {
            place2 = Cell{curKey, curValue, true};
            size_++;
            return;
        }
        // Во второй таблице тоже занято: выталкиваем оттуда обратно в первую
        swap(curKey, place2.key);
        swap(curValue, place2.value);
    }

    // 4. Зациклились: увеличиваем таблицы и вставляем ключ, оставшийся без места
    Rehash(capacity_ * 2);
    Insert(curKey, curValue);
}

// Ключ может быть только в двух местах — проверяем оба
bool CuckooHashTable::Find(const string& key, string& value) const {
    const Cell& cell1 = table1_[Index1(key)];
    if (cell1.used && cell1.key == key) {
        value = cell1.value;
        return true;
    }
    const Cell& cell2 = table2_[Index2(key)];
    if (cell2.used && cell2.key == key) {
        value = cell2.value;
        return true;
    }
    return false;
}

bool CuckooHashTable::Remove(const string& key) {
    Cell& cell1 = table1_[Index1(key)];
    if (cell1.used && cell1.key == key) {
        cell1 = Cell{};
        size_--;
        return true;
    }
    Cell& cell2 = table2_[Index2(key)];
    if (cell2.used && cell2.key == key) {
        cell2 = Cell{};
        size_--;
        return true;
    }
    return false;
}

int CuckooHashTable::Size() const {
    return size_;
}

void CuckooHashTable::Clear() {
    for (int i = 0; i < capacity_; i++) {
        table1_[i] = Cell{};
        table2_[i] = Cell{};
    }
    size_ = 0;
}

// Сначала пары из первой таблицы, потом из второй
void CuckooHashTable::GetAll(Array& keys, Array& values) const {
    for (int i = 0; i < capacity_; i++) {
        if (table1_[i].used) {
            keys.PushBack(table1_[i].key);
            values.PushBack(table1_[i].value);
        }
    }
    for (int i = 0; i < capacity_; i++) {
        if (table2_[i].used) {
            keys.PushBack(table2_[i].key);
            values.PushBack(table2_[i].value);
        }
    }
}

int CuckooHashTable::Capacity() const {
    return capacity_;
}
