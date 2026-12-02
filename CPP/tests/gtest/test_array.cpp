// Тесты GoogleTest для класса Array
#include <gtest/gtest.h>

#include <fstream>
#include <stdexcept>

#include "array.h"

TEST(ArrayTest, NewArrayIsEmpty) {
    const Array arr;
    EXPECT_EQ(arr.Size(), 0);
    EXPECT_EQ(arr.ToString(), "[]");
}

TEST(ArrayTest, PushBackAndGet) {
    Array arr;
    for (int i = 0; i < 10; i++) {  // больше начальной ёмкости 4 — массив расширится
        arr.PushBack(std::to_string(i));
    }
    EXPECT_EQ(arr.Size(), 10);
    EXPECT_EQ(arr.Get(0), "0");
    EXPECT_EQ(arr.Get(9), "9");
}

TEST(ArrayTest, Insert) {
    Array arr;
    arr.PushBack("b");
    arr.Insert(0, "a");  // в начало
    arr.Insert(2, "d");  // в конец
    arr.Insert(2, "c");  // в середину
    EXPECT_EQ(arr.ToString(), "[a, b, c, d]");
    for (int i = 0; i < 10; i++) {
        arr.Insert(0, "x");  // вставка с расширением массива
    }
    EXPECT_EQ(arr.Size(), 14);
    EXPECT_THROW(arr.Insert(-1, "x"), std::out_of_range);
    EXPECT_THROW(arr.Insert(100, "x"), std::out_of_range);
}

TEST(ArrayTest, SetFindRemove) {
    Array arr;
    arr.PushBack("a");
    arr.PushBack("b");
    arr.PushBack("c");
    arr.Set(1, "B");
    EXPECT_EQ(arr.Find("B"), 1);
    EXPECT_EQ(arr.Find("zzz"), -1);
    EXPECT_EQ(arr.Remove(0), "a");  // Remove возвращает удалённый элемент
    EXPECT_EQ(arr.ToString(), "[B, c]");
}

TEST(ArrayTest, WrongIndexThrows) {
    Array arr;
    arr.PushBack("a");
    EXPECT_THROW(arr.Get(1), std::out_of_range);
    EXPECT_THROW(arr.Get(-1), std::out_of_range);
    EXPECT_THROW(arr.Set(5, "x"), std::out_of_range);
    EXPECT_THROW(arr.Remove(5), std::out_of_range);
}

TEST(ArrayTest, Clear) {
    Array arr;
    arr.PushBack("a");
    arr.Clear();
    EXPECT_EQ(arr.Size(), 0);
    arr.PushBack("b");
    EXPECT_EQ(arr.ToString(), "[b]");
}

TEST(ArrayTest, BinaryFile) {
    Array arr;
    arr.PushBack("hello");
    arr.PushBack("");
    arr.PushBack("строка с пробелами");
    arr.SaveBinary("test_array.bin");

    Array loaded;
    loaded.PushBack("old");  // старое содержимое должно замениться
    loaded.LoadBinary("test_array.bin");
    EXPECT_EQ(loaded.ToString(), arr.ToString());
}

TEST(ArrayTest, TextFile) {
    Array arr;
    arr.PushBack("one");
    arr.PushBack("two");
    arr.SaveText("test_array.txt");

    std::ifstream file("test_array.txt");
    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    EXPECT_EQ(content, "2\none\ntwo\n");

    Array loaded;
    loaded.LoadText("test_array.txt");
    EXPECT_EQ(loaded.ToString(), "[one, two]");
}
