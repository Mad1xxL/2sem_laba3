#pragma once

#include <string>


class Array {
public:
    Array();
    ~Array();

    // Копирование запрещено: иначе два объекта делили бы один блок памяти
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;

    // Добавление
    void PushBack(const std::string& value);
    void Insert(int index, const std::string& value);

    // Чтение и поиск
    std::string Get(int index) const;
    int Find(const std::string& value) const;
    int Size() const;
    std::string ToString() const;

    // Изменение и удаление
    void Set(int index, const std::string& value);
    std::string Remove(int index);
    void Clear();

    // Работа с файлами
    void SaveBinary(const std::string& filename) const;
    void LoadBinary(const std::string& filename);
    void SaveText(const std::string& filename) const;
    void LoadText(const std::string& filename);

private:
    void Grow();
    void CheckIndex(int index) const;

    std::string* data_;  // блок памяти
    int size_;           // сколько элементов сейчас
    int capacity_;       // сколько помещается в блок
};
