// Тесты Catch2. Функцию main даёт библиотека Catch2Main.
// SECTION — особенность Catch2: код в начале TEST_CASE выполняется
// заново перед каждой секцией, поэтому секции не мешают друг другу.
#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <stdexcept>

#include "array.h"
#include "doubly_list.h"
#include "forward_list.h"
#include "hash_table.h"
#include "queue.h"
#include "stack.h"
#include "tree.h"

// Массив и файлы

TEST_CASE("Array") {
    Array arr;
    arr.PushBack("a");
    arr.PushBack("b");

    SECTION("вставка") {
        arr.Insert(0, "start");
        arr.Insert(arr.Size(), "end");
        arr.Insert(1, "mid");
        REQUIRE(arr.ToString() == "[start, mid, a, b, end]");
        for (int i = 0; i < 10; i++) {
            arr.Insert(0, "x");  // с расширением
        }
        REQUIRE(arr.Size() == 15);
        REQUIRE_THROWS_AS(arr.Insert(-1, "x"), std::out_of_range);
        REQUIRE_THROWS_AS(arr.Insert(100, "x"), std::out_of_range);
    }
    SECTION("чтение, замена, удаление") {
        arr.Set(0, "A");
        REQUIRE(arr.Get(0) == "A");
        REQUIRE(arr.Find("b") == 1);
        REQUIRE(arr.Find("zzz") == -1);
        REQUIRE(arr.Remove(0) == "A");
        REQUIRE(arr.ToString() == "[b]");
        REQUIRE_THROWS_AS(arr.Get(5), std::out_of_range);
        REQUIRE_THROWS_AS(arr.Set(-1, "x"), std::out_of_range);
        REQUIRE_THROWS_AS(arr.Remove(5), std::out_of_range);
        arr.Clear();
        REQUIRE(arr.Size() == 0);
    }
    SECTION("файлы") {
        arr.SaveBinary("catch2_array.bin");
        arr.SaveText("catch2_array.txt");
        Array fromBinary;
        fromBinary.LoadBinary("catch2_array.bin");
        Array fromText;
        fromText.LoadText("catch2_array.txt");
        REQUIRE(fromBinary.ToString() == "[a, b]");
        REQUIRE(fromText.ToString() == "[a, b]");
    }
}

TEST_CASE("Испорченные файлы") {
    Array arr;
    REQUIRE_THROWS_AS(arr.LoadText("no_such_file.txt"), std::runtime_error);
    REQUIRE_THROWS_AS(arr.SaveBinary("no_such_dir/file.bin"), std::runtime_error);

    std::ofstream("catch2_bad1.txt") << "-5\n";  // отрицательное количество
    REQUIRE_THROWS_AS(arr.LoadText("catch2_bad1.txt"), std::runtime_error);
    std::ofstream("catch2_bad2.txt") << "2\nx\n";  // строк меньше, чем обещано
    REQUIRE_THROWS_AS(arr.LoadText("catch2_bad2.txt"), std::runtime_error);
    std::ofstream("catch2_bad3.txt") << "1\r\nwin\r\n";  // файл из Windows
    arr.LoadText("catch2_bad3.txt");
    REQUIRE(arr.ToString() == "[win]");

    std::ofstream("catch2_bad1.bin") << "a";
    REQUIRE_THROWS_AS(arr.LoadBinary("catch2_bad1.bin"), std::runtime_error);

    const int count = 1;
    const int length = 4;
    std::ofstream out("catch2_bad2.bin", std::ios::binary);  // обещано 4 символа, есть 1
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    out.write(reinterpret_cast<const char*>(&length), sizeof(length));
    out << "x";
    out.close();
    REQUIRE_THROWS_AS(arr.LoadBinary("catch2_bad2.bin"), std::runtime_error);

    const int huge = 2000000000;
    std::ofstream out2("catch2_bad3.bin", std::ios::binary);  // слишком большая длина
    out2.write(reinterpret_cast<const char*>(&count), sizeof(count));
    out2.write(reinterpret_cast<const char*>(&huge), sizeof(huge));
    out2.close();
    REQUIRE_THROWS_AS(arr.LoadBinary("catch2_bad3.bin"), std::runtime_error);
}

// Списки

TEST_CASE("ForwardList") {
    ForwardList list;
    for (const std::string value : {"a", "b", "c", "d"}) {
        list.PushBack(value);
    }

    SECTION("вставка") {
        REQUIRE(list.InsertBefore("a", "0"));
        REQUIRE(list.InsertBefore("c", "x"));
        REQUIRE(list.InsertAfter("d", "e"));
        REQUIRE(list.InsertAfter("a", "y"));
        REQUIRE_FALSE(list.InsertBefore("zzz", "z"));
        REQUIRE_FALSE(list.InsertAfter("zzz", "z"));
        list.PushFront("-1");
        REQUIRE(list.ToString() == "[-1 -> 0 -> a -> y -> b -> x -> c -> d -> e]");
    }
    SECTION("удаление возвращает значение") {
        REQUIRE(list.PopFront() == "a");
        REQUIRE(list.PopBack() == "d");
        REQUIRE(list.RemoveAfter("b") == "c");
        list.PushBack("z");
        REQUIRE(list.RemoveBefore("z") == "b");
        REQUIRE_THROWS_AS(list.RemoveBefore("z"), std::out_of_range);
        REQUIRE_THROWS_AS(list.RemoveAfter("z"), std::out_of_range);
        REQUIRE(list.RemoveValue("z"));
        REQUIRE_FALSE(list.RemoveValue("z"));
        REQUIRE_THROWS_AS(list.PopFront(), std::out_of_range);
        REQUIRE_THROWS_AS(list.PopBack(), std::out_of_range);
    }
    SECTION("поиск") {
        REQUIRE(list.Get(3) == "d");
        REQUIRE_THROWS_AS(list.Get(4), std::out_of_range);
        REQUIRE(list.Find("c") == 2);
        REQUIRE(list.Find("zzz") == -1);
        REQUIRE(list.Contains("b"));
    }
    SECTION("файлы") {
        list.SaveBinary("catch2_flist.bin");
        list.SaveText("catch2_flist.txt");
        ForwardList fromBinary;
        fromBinary.LoadBinary("catch2_flist.bin");
        ForwardList fromText;
        fromText.LoadText("catch2_flist.txt");
        REQUIRE(fromBinary.ToString() == list.ToString());
        REQUIRE(fromText.Size() == 4);
        fromText.Clear();
        REQUIRE(fromText.Size() == 0);
    }
}

TEST_CASE("DoublyList") {
    DoublyList list;
    for (const std::string value : {"a", "b", "c", "d"}) {
        list.PushBack(value);
    }

    SECTION("вставка и обратный порядок") {
        list.PushFront("0");
        REQUIRE(list.InsertBefore("c", "x"));
        REQUIRE(list.InsertAfter("d", "e"));
        REQUIRE_FALSE(list.InsertBefore("zzz", "z"));
        REQUIRE_FALSE(list.InsertAfter("zzz", "z"));
        REQUIRE(list.ToString() == "[0 <-> a <-> b <-> x <-> c <-> d <-> e]");
        REQUIRE(list.ToStringReverse() == "[e <-> d <-> c <-> x <-> b <-> a <-> 0]");
    }
    SECTION("удаление возвращает значение") {
        REQUIRE(list.PopFront() == "a");
        REQUIRE(list.PopBack() == "d");
        REQUIRE(list.RemoveBefore("c") == "b");
        list.PushBack("z");
        REQUIRE(list.RemoveAfter("c") == "z");
        REQUIRE_THROWS_AS(list.RemoveBefore("c"), std::out_of_range);
        REQUIRE_THROWS_AS(list.RemoveAfter("c"), std::out_of_range);
        REQUIRE(list.RemoveValue("c"));
        REQUIRE_FALSE(list.RemoveValue("c"));
        REQUIRE_THROWS_AS(list.PopFront(), std::out_of_range);
        REQUIRE_THROWS_AS(list.PopBack(), std::out_of_range);
    }
    SECTION("поиск и файлы") {
        REQUIRE(list.Get(0) == "a");
        REQUIRE_THROWS_AS(list.Get(-1), std::out_of_range);
        REQUIRE(list.Find("d") == 3);
        REQUIRE(list.Find("zzz") == -1);
        REQUIRE(list.Contains("c"));
        list.SaveBinary("catch2_dlist.bin");
        list.SaveText("catch2_dlist.txt");
        DoublyList fromBinary;
        fromBinary.LoadBinary("catch2_dlist.bin");
        DoublyList fromText;
        fromText.LoadText("catch2_dlist.txt");
        REQUIRE(fromBinary.ToStringReverse() == "[d <-> c <-> b <-> a]");
        REQUIRE(fromText.ToString() == list.ToString());
        fromText.Clear();
        REQUIRE(fromText.Size() == 0);
    }
}

// Стек и очередь

TEST_CASE("Stack и Queue") {
    Stack stack;
    Queue queue;
    REQUIRE_THROWS_AS(stack.Pop(), std::out_of_range);
    REQUIRE_THROWS_AS(stack.Peek(), std::out_of_range);
    REQUIRE_THROWS_AS(queue.Pop(), std::out_of_range);
    REQUIRE_THROWS_AS(queue.Front(), std::out_of_range);
    for (const std::string value : {"1", "2", "3"}) {
        stack.Push(value);
        queue.Push(value);
    }

    SECTION("порядок извлечения") {
        REQUIRE(stack.Peek() == "3");
        REQUIRE(stack.Pop() == "3");
        REQUIRE(queue.Front() == "1");
        REQUIRE(queue.Pop() == "1");
        REQUIRE(stack.ToString() == "[2 | 1]");
        REQUIRE(queue.ToString() == "[2, 3]");
        REQUIRE(queue.Pop() == "2");
        REQUIRE(queue.Pop() == "3");
        queue.Push("again");
        REQUIRE(queue.Front() == "again");
    }
    SECTION("файлы и очистка") {
        stack.SaveBinary("catch2_stack.bin");
        stack.SaveText("catch2_stack.txt");
        queue.SaveBinary("catch2_queue.bin");
        queue.SaveText("catch2_queue.txt");
        Stack stackBinary;
        Stack stackText;
        Queue queueBinary;
        Queue queueText;
        stackBinary.LoadBinary("catch2_stack.bin");
        stackText.LoadText("catch2_stack.txt");
        queueBinary.LoadBinary("catch2_queue.bin");
        queueText.LoadText("catch2_queue.txt");
        REQUIRE(stackBinary.Peek() == "3");
        REQUIRE(stackText.ToString() == "[3 | 2 | 1]");
        REQUIRE(queueBinary.Front() == "1");
        REQUIRE(queueText.ToString() == "[1, 2, 3]");
        stack.Clear();
        queue.Clear();
        REQUIRE(stack.Size() == 0);
        REQUIRE(queue.Size() == 0);
    }
}

// Хеш-таблицы

// Одна функция проверяет любую таблицу через ссылку на базовый класс
static void CheckTable(HashTable& table, HashTable& fromBinary, HashTable& fromText) {
    REQUIRE(table.ToString() == "{}");
    for (int i = 0; i < 500; i++) {
        table.Insert("key" + std::to_string(i), std::to_string(i));
    }
    table.Insert("key1", "one");
    REQUIRE(table.Size() == 500);
    std::string value;
    for (int i = 2; i < 500; i++) {
        REQUIRE(table.Find("key" + std::to_string(i), value));
        REQUIRE(value == std::to_string(i));
    }
    REQUIRE(table.Find("key1", value));
    REQUIRE(value == "one");
    REQUIRE_FALSE(table.Find("nope", value));
    REQUIRE(table.Contains("key0"));

    table.SaveBinary("catch2_table.bin");
    table.SaveText("catch2_table.txt");
    fromBinary.LoadBinary("catch2_table.bin");
    fromText.LoadText("catch2_table.txt");
    REQUIRE(fromBinary.Size() == 500);
    REQUIRE(fromText.Contains("key499"));

    for (int i = 0; i < 500; i++) {
        REQUIRE(table.Remove("key" + std::to_string(i)));
    }
    REQUIRE_FALSE(table.Remove("key0"));
    table.Insert("k", "v");
    REQUIRE(table.ToString() == "{k: v}");
    table.Clear();
    REQUIRE(table.Size() == 0);
}

TEST_CASE("ChainHashTable") {
    ChainHashTable table;
    ChainHashTable fromBinary;
    ChainHashTable fromText;
    CheckTable(table, fromBinary, fromText);
    REQUIRE(table.Capacity() > 8);

    ChainHashTable small;  // удаление из середины цепочки
    std::string keys[3];
    int found = 0;
    for (int i = 0; found < 3; i++) {
        if (Hash1(std::to_string(i)) % 8 == 0) {
            keys[found++] = std::to_string(i);
        }
    }
    for (const std::string& key : keys) {
        small.Insert(key, "v");
    }
    REQUIRE(small.Remove(keys[1]));
    REQUIRE(small.Remove(keys[0]));
    REQUIRE(small.Remove(keys[2]));
}

TEST_CASE("CuckooHashTable") {
    CuckooHashTable table;
    CuckooHashTable fromBinary;
    CuckooHashTable fromText;
    CheckTable(table, fromBinary, fromText);
    REQUIRE(table.Capacity() > 8);

    CuckooHashTable second;  // ключи во второй таблице
    for (int i = 0; i < 200; i++) {
        second.Insert(std::to_string(i), "old");
    }
    for (int i = 0; i < 200; i++) {
        second.Insert(std::to_string(i), "new");
    }
    std::string value;
    for (int i = 0; i < 200; i++) {
        REQUIRE(second.Find(std::to_string(i), value));
        REQUIRE(value == "new");
        REQUIRE(second.Remove(std::to_string(i)));
    }
    REQUIRE(Hash1("ab") == 97U * 31U + 98U);
    REQUIRE(Hash2("") == 2166136261U);
}

// Дерево

TEST_CASE("CompleteBinaryTree") {
    CompleteBinaryTree tree;
    REQUIRE(tree.Draw() == "(пусто)");
    REQUIRE(tree.LevelOrder() == "");
    REQUIRE_FALSE(tree.Contains(1));
    REQUIRE_FALSE(tree.Remove(1));
    for (int value = 1; value <= 6; value++) {
        tree.Insert(value);
    }

    SECTION("обходы") {
        REQUIRE(tree.LevelOrder() == "1 2 3 4 5 6");
        REQUIRE(tree.InOrder() == "4 2 5 1 6 3");
        REQUIRE(tree.PreOrder() == "1 2 4 5 3 6");
        REQUIRE(tree.PostOrder() == "4 5 2 6 3 1");
        REQUIRE(tree.Height() == 3);
        REQUIRE(tree.Contains(6));
        REQUIRE_FALSE(tree.Contains(7));
        REQUIRE(tree.Draw() == "1\n|-- L: 2\n|   |-- L: 4\n|   `-- R: 5\n`-- R: 3\n    `-- L: 6");
    }
    SECTION("удаление") {
        REQUIRE(tree.Remove(6));  // последний узел — левый ребёнок
        REQUIRE(tree.Remove(5));  // последний узел — правый ребёнок
        REQUIRE(tree.Remove(1));  // на место 1 встаёт 4
        REQUIRE(tree.LevelOrder() == "4 2 3");
        REQUIRE_FALSE(tree.Remove(42));
        for (const int value : {4, 2, 3}) {
            REQUIRE(tree.Remove(value));
        }
        REQUIRE(tree.Size() == 0);
    }
    SECTION("файлы") {
        tree.SaveBinary("catch2_tree.bin");
        tree.SaveText("catch2_tree.txt");
        CompleteBinaryTree fromBinary;
        fromBinary.LoadBinary("catch2_tree.bin");
        CompleteBinaryTree fromText;
        fromText.LoadText("catch2_tree.txt");
        REQUIRE(fromBinary.Draw() == tree.Draw());
        REQUIRE(fromText.LevelOrder() == "1 2 3 4 5 6");

        CompleteBinaryTree empty;
        empty.SaveBinary("catch2_tree_empty.bin");
        empty.SaveText("catch2_tree_empty.txt");
        fromBinary.LoadBinary("catch2_tree_empty.bin");
        fromText.LoadText("catch2_tree_empty.txt");
        REQUIRE(fromBinary.Size() == 0);

        std::ofstream("catch2_tree_bad.txt") << "1\nabc\n";
        REQUIRE_THROWS_AS(tree.LoadText("catch2_tree_bad.txt"), std::runtime_error);
        tree.Clear();
        REQUIRE(tree.Size() == 0);
    }
}
