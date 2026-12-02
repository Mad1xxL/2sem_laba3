// Тесты GoogleTest для хеш-таблиц.
// Обе таблицы проверяются одними и теми же функциями через ссылку
// на базовый класс HashTable
#include <gtest/gtest.h>

#include "hash_table.h"

namespace {

void CheckInsertAndFind(HashTable& table) {
    table.Insert("one", "1");
    table.Insert("two", "2");
    EXPECT_EQ(table.Size(), 2);
    std::string value;
    EXPECT_TRUE(table.Find("one", value));
    EXPECT_EQ(value, "1");
    EXPECT_FALSE(table.Find("three", value));
    table.Insert("one", "100");  // такой ключ уже есть — меняется значение
    EXPECT_EQ(table.Size(), 2);
    EXPECT_TRUE(table.Find("one", value));
    EXPECT_EQ(value, "100");
    EXPECT_TRUE(table.Contains("two"));
    EXPECT_FALSE(table.Contains("three"));
}

void CheckRemove(HashTable& table) {
    table.Insert("a", "1");
    table.Insert("b", "2");
    EXPECT_TRUE(table.Remove("a"));
    EXPECT_FALSE(table.Remove("a"));
    EXPECT_FALSE(table.Contains("a"));
    EXPECT_TRUE(table.Remove("b"));
    EXPECT_EQ(table.Size(), 0);
}

// Много ключей: таблица должна несколько раз увеличиться и ничего не потерять
void CheckManyKeys(HashTable& table) {
    for (int i = 0; i < 1000; i++) {
        table.Insert("key" + std::to_string(i), std::to_string(i));
    }
    EXPECT_EQ(table.Size(), 1000);
    std::string value;
    for (int i = 0; i < 1000; i++) {
        ASSERT_TRUE(table.Find("key" + std::to_string(i), value));
        ASSERT_EQ(value, std::to_string(i));
    }
    for (int i = 0; i < 1000; i += 2) {
        EXPECT_TRUE(table.Remove("key" + std::to_string(i)));
    }
    EXPECT_EQ(table.Size(), 500);
    table.Clear();
    EXPECT_EQ(table.Size(), 0);
    EXPECT_FALSE(table.Contains("key1"));
}

void CheckFiles(HashTable& table, HashTable& fromBinary, HashTable& fromText) {
    table.Insert("apple", "1");
    table.Insert("banana", "2");
    table.Insert("cherry", "3");
    table.SaveBinary("test_table.bin");
    table.SaveText("test_table.txt");
    fromBinary.LoadBinary("test_table.bin");
    fromText.LoadText("test_table.txt");
    EXPECT_EQ(fromBinary.Size(), 3);
    EXPECT_EQ(fromText.Size(), 3);
    std::string value;
    EXPECT_TRUE(fromBinary.Find("banana", value));
    EXPECT_EQ(value, "2");
    EXPECT_TRUE(fromText.Find("cherry", value));
    EXPECT_EQ(value, "3");
}

}  // namespace

TEST(ChainHashTableTest, InsertAndFind) {
    ChainHashTable table;
    CheckInsertAndFind(table);
}

TEST(ChainHashTableTest, Remove) {
    ChainHashTable table;
    CheckRemove(table);
}

TEST(ChainHashTableTest, ManyKeys) {
    ChainHashTable table;
    CheckManyKeys(table);
    EXPECT_GT(table.Capacity(), 8);  // корзин стало больше начальных 8
}

TEST(ChainHashTableTest, Files) {
    ChainHashTable table;
    ChainHashTable fromBinary;
    ChainHashTable fromText;
    CheckFiles(table, fromBinary, fromText);
}

TEST(ChainHashTableTest, RemoveFromMiddleOfChain) {
    ChainHashTable table;
    // ключи с одинаковым остатком от деления хеша на 8 попадают в одну корзину
    std::string first;
    std::string second;
    std::string third;
    for (int i = 0; third.empty(); i++) {
        const std::string key = std::to_string(i);
        if (Hash1(key) % 8 != 0) {
            continue;
        }
        if (first.empty()) {
            first = key;
        } else if (second.empty()) {
            second = key;
        } else {
            third = key;
        }
    }
    table.Insert(first, "1");
    table.Insert(second, "2");
    table.Insert(third, "3");  // цепочка: third -> second -> first
    EXPECT_TRUE(table.Remove(second));  // из середины
    EXPECT_TRUE(table.Remove(first));   // из конца
    EXPECT_TRUE(table.Remove(third));   // из начала
    EXPECT_FALSE(table.Remove("zzz"));
}

TEST(CuckooHashTableTest, InsertAndFind) {
    CuckooHashTable table;
    CheckInsertAndFind(table);
}

TEST(CuckooHashTableTest, Remove) {
    CuckooHashTable table;
    CheckRemove(table);
}

TEST(CuckooHashTableTest, ManyKeys) {
    CuckooHashTable table;
    CheckManyKeys(table);
    EXPECT_GT(table.Capacity(), 8);
}

TEST(CuckooHashTableTest, Files) {
    CuckooHashTable table;
    CuckooHashTable fromBinary;
    CuckooHashTable fromText;
    CheckFiles(table, fromBinary, fromText);
}

// Ключи, вытолкнутые во вторую таблицу, тоже находятся, меняются и удаляются
TEST(CuckooHashTableTest, KeysInSecondTable) {
    CuckooHashTable table;
    for (int i = 0; i < 200; i++) {
        table.Insert(std::to_string(i), "old");
    }
    for (int i = 0; i < 200; i++) {
        table.Insert(std::to_string(i), "new");
    }
    EXPECT_EQ(table.Size(), 200);
    std::string value;
    for (int i = 0; i < 200; i++) {
        ASSERT_TRUE(table.Find(std::to_string(i), value));
        ASSERT_EQ(value, "new");
        ASSERT_TRUE(table.Remove(std::to_string(i)));
    }
    EXPECT_EQ(table.Size(), 0);
}

TEST(HashTableTest, ToString) {
    ChainHashTable table;
    EXPECT_EQ(table.ToString(), "{}");
    table.Insert("k", "v");
    EXPECT_EQ(table.ToString(), "{k: v}");
    table.Insert("k2", "v2");
    EXPECT_EQ(table.ToString().size(), std::string("{k: v, k2: v2}").size());
}

TEST(HashTableTest, HashFunctions) {
    EXPECT_EQ(Hash1("ab"), 97U * 31U + 98U);  // 'a' = 97, 'b' = 98
    EXPECT_NE(Hash1("abc"), Hash2("abc"));    // функции разные
    EXPECT_EQ(Hash2(""), 2166136261U);
}
