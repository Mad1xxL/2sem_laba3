// Тесты Boost.Test. Библиотека подключается целиком из заголовка (included),
// поэтому линковать ничего не нужно. BOOST_TEST_MODULE создаёт функцию main.
#define BOOST_TEST_MODULE Laba3BoostTests
#include <boost/test/included/unit_test.hpp>

#include <fstream>
#include <stdexcept>

#include "array.h"
#include "doubly_list.h"
#include "forward_list.h"
#include "hash_table.h"
#include "queue.h"
#include "stack.h"
#include "tree.h"

// Массив

BOOST_AUTO_TEST_SUITE(ArrayTests)

BOOST_AUTO_TEST_CASE(push_insert_get) {
    Array arr;
    BOOST_TEST(arr.ToString() == "[]");
    arr.PushBack("b");
    arr.Insert(0, "a");
    arr.Insert(2, "d");
    arr.Insert(2, "c");
    BOOST_TEST(arr.ToString() == "[a, b, c, d]");
    for (int i = 0; i < 10; i++) {
        arr.Insert(0, "x");  // вставка с расширением массива
    }
    BOOST_TEST(arr.Size() == 14);
    BOOST_TEST(arr.Get(13) == "d");
    BOOST_CHECK_THROW(arr.Insert(-1, "x"), std::out_of_range);
    BOOST_CHECK_THROW(arr.Insert(100, "x"), std::out_of_range);
}

BOOST_AUTO_TEST_CASE(set_find_remove_clear) {
    Array arr;
    for (int i = 0; i < 6; i++) {
        arr.PushBack(std::to_string(i));
    }
    arr.Set(1, "one");
    BOOST_TEST(arr.Find("one") == 1);
    BOOST_TEST(arr.Find("zzz") == -1);
    BOOST_TEST(arr.Remove(0) == "0");
    BOOST_TEST(arr.Get(0) == "one");
    BOOST_CHECK_THROW(arr.Get(-1), std::out_of_range);
    BOOST_CHECK_THROW(arr.Set(10, "x"), std::out_of_range);
    BOOST_CHECK_THROW(arr.Remove(10), std::out_of_range);
    arr.Clear();
    BOOST_TEST(arr.Size() == 0);
}

BOOST_AUTO_TEST_CASE(files) {
    Array arr;
    arr.PushBack("hello");
    arr.PushBack("");
    arr.SaveBinary("boost_array.bin");
    arr.SaveText("boost_array.txt");
    Array fromBinary;
    fromBinary.LoadBinary("boost_array.bin");
    Array fromText;
    fromText.LoadText("boost_array.txt");
    BOOST_TEST(fromBinary.ToString() == "[hello, ]");
    BOOST_TEST(fromText.ToString() == "[hello, ]");
}

BOOST_AUTO_TEST_SUITE_END()

// Ошибки файлов

BOOST_AUTO_TEST_SUITE(FileErrorTests)

BOOST_AUTO_TEST_CASE(missing_and_broken_files) {
    Array arr;
    BOOST_CHECK_THROW(arr.LoadBinary("no_such_file.bin"), std::runtime_error);
    BOOST_CHECK_THROW(arr.SaveText("no_such_dir/file.txt"), std::runtime_error);

    std::ofstream("boost_bad1.txt") << "abc\n";  // в первой строке не число
    BOOST_CHECK_THROW(arr.LoadText("boost_bad1.txt"), std::runtime_error);
    std::ofstream("boost_bad2.txt") << "3\nx\n";  // строк меньше, чем обещано
    BOOST_CHECK_THROW(arr.LoadText("boost_bad2.txt"), std::runtime_error);
    std::ofstream("boost_bad3.txt") << "1\r\nwin\r\n";  // файл из Windows
    arr.LoadText("boost_bad3.txt");
    BOOST_TEST(arr.ToString() == "[win]");

    std::ofstream("boost_bad1.bin") << "ab";  // количество не прочитать
    BOOST_CHECK_THROW(arr.LoadBinary("boost_bad1.bin"), std::runtime_error);

    const int count = 1;
    const int length = 5;
    std::ofstream out("boost_bad2.bin", std::ios::binary);  // обещано 5 символов, есть 2
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    out.write(reinterpret_cast<const char*>(&length), sizeof(length));
    out << "he";
    out.close();
    BOOST_CHECK_THROW(arr.LoadBinary("boost_bad2.bin"), std::runtime_error);

    const int negative = -1;
    std::ofstream out2("boost_bad3.bin", std::ios::binary);  // отрицательная длина
    out2.write(reinterpret_cast<const char*>(&count), sizeof(count));
    out2.write(reinterpret_cast<const char*>(&negative), sizeof(negative));
    out2.close();
    BOOST_CHECK_THROW(arr.LoadBinary("boost_bad3.bin"), std::runtime_error);
}

BOOST_AUTO_TEST_SUITE_END()

// Списки

BOOST_AUTO_TEST_SUITE(ListTests)

BOOST_AUTO_TEST_CASE(forward_list_add) {
    ForwardList list;
    list.PushBack("b");
    list.PushBack("d");
    list.PushFront("a0");
    BOOST_TEST(list.InsertBefore("a0", "a"));  // перед головой
    BOOST_TEST(list.InsertBefore("d", "c"));
    BOOST_TEST(list.InsertAfter("d", "e"));  // после хвоста
    BOOST_TEST(list.InsertAfter("a", "a1"));
    BOOST_TEST(!list.InsertBefore("zzz", "x"));
    BOOST_TEST(!list.InsertAfter("zzz", "x"));
    BOOST_TEST(list.ToString() == "[a -> a1 -> a0 -> b -> c -> d -> e]");
    BOOST_TEST(list.Get(6) == "e");
    BOOST_CHECK_THROW(list.Get(7), std::out_of_range);
    BOOST_TEST(list.Find("c") == 4);
    BOOST_TEST(list.Find("zzz") == -1);
    BOOST_TEST(list.Contains("a1"));
}

BOOST_AUTO_TEST_CASE(forward_list_remove) {
    ForwardList list;
    for (const std::string value : {"a", "b", "c", "d"}) {
        list.PushBack(value);
    }
    BOOST_TEST(list.RemoveBefore("c") == "b");
    BOOST_TEST(list.RemoveAfter("c") == "d");
    BOOST_TEST(list.RemoveBefore("c") == "a");
    BOOST_CHECK_THROW(list.RemoveBefore("c"), std::out_of_range);
    BOOST_CHECK_THROW(list.RemoveAfter("c"), std::out_of_range);
    BOOST_TEST(list.RemoveValue("c"));
    BOOST_TEST(!list.RemoveValue("c"));
    BOOST_CHECK_THROW(list.PopFront(), std::out_of_range);
    BOOST_CHECK_THROW(list.PopBack(), std::out_of_range);
    list.PushFront("x");
    list.PushBack("y");
    BOOST_TEST(list.PopBack() == "y");
    BOOST_TEST(list.PopFront() == "x");

    list.PushBack("f1");
    list.PushBack("f2");
    list.SaveBinary("boost_flist.bin");
    list.SaveText("boost_flist.txt");
    ForwardList fromBinary;
    fromBinary.LoadBinary("boost_flist.bin");
    ForwardList fromText;
    fromText.LoadText("boost_flist.txt");
    BOOST_TEST(fromBinary.ToString() == "[f1 -> f2]");
    BOOST_TEST(fromText.Size() == 2);
    fromText.Clear();
    BOOST_TEST(fromText.Size() == 0);
}

BOOST_AUTO_TEST_CASE(doubly_list) {
    DoublyList list;
    list.PushBack("b");
    list.PushBack("d");
    list.PushFront("a");
    BOOST_TEST(list.InsertBefore("d", "c"));
    BOOST_TEST(list.InsertAfter("d", "e"));
    BOOST_TEST(!list.InsertBefore("zzz", "x"));
    BOOST_TEST(!list.InsertAfter("zzz", "x"));
    BOOST_TEST(list.ToString() == "[a <-> b <-> c <-> d <-> e]");
    BOOST_TEST(list.ToStringReverse() == "[e <-> d <-> c <-> b <-> a]");
    BOOST_TEST(list.Get(4) == "e");
    BOOST_CHECK_THROW(list.Get(5), std::out_of_range);
    BOOST_TEST(list.Find("c") == 2);
    BOOST_TEST(list.Find("zzz") == -1);
    BOOST_TEST(list.Contains("b"));

    BOOST_TEST(list.RemoveBefore("c") == "b");
    BOOST_TEST(list.RemoveAfter("c") == "d");
    BOOST_CHECK_THROW(list.RemoveBefore("a"), std::out_of_range);
    BOOST_CHECK_THROW(list.RemoveAfter("e"), std::out_of_range);
    BOOST_TEST(list.RemoveValue("c"));
    BOOST_TEST(!list.RemoveValue("c"));
    BOOST_TEST(list.PopFront() == "a");
    BOOST_TEST(list.PopBack() == "e");
    BOOST_CHECK_THROW(list.PopFront(), std::out_of_range);
    BOOST_CHECK_THROW(list.PopBack(), std::out_of_range);

    list.PushBack("x");
    list.PushBack("y");
    list.SaveBinary("boost_dlist.bin");
    list.SaveText("boost_dlist.txt");
    DoublyList fromBinary;
    fromBinary.LoadBinary("boost_dlist.bin");
    DoublyList fromText;
    fromText.LoadText("boost_dlist.txt");
    BOOST_TEST(fromBinary.ToStringReverse() == "[y <-> x]");
    BOOST_TEST(fromText.ToString() == "[x <-> y]");
    fromText.Clear();
    BOOST_TEST(fromText.Size() == 0);
}

BOOST_AUTO_TEST_SUITE_END()

// Стек и очередь

BOOST_AUTO_TEST_SUITE(StackQueueTests)

BOOST_AUTO_TEST_CASE(stack) {
    Stack stack;
    BOOST_CHECK_THROW(stack.Pop(), std::out_of_range);
    BOOST_CHECK_THROW(stack.Peek(), std::out_of_range);
    stack.Push("1");
    stack.Push("2");
    stack.Push("3");
    BOOST_TEST(stack.ToString() == "[3 | 2 | 1]");
    BOOST_TEST(stack.Peek() == "3");
    BOOST_TEST(stack.Pop() == "3");
    stack.SaveBinary("boost_stack.bin");
    stack.SaveText("boost_stack.txt");
    Stack fromBinary;
    fromBinary.LoadBinary("boost_stack.bin");
    Stack fromText;
    fromText.LoadText("boost_stack.txt");
    BOOST_TEST(fromBinary.Peek() == "2");  // вершина осталась вершиной
    BOOST_TEST(fromText.ToString() == "[2 | 1]");
    stack.Clear();
    BOOST_TEST(stack.Size() == 0);
}

BOOST_AUTO_TEST_CASE(queue) {
    Queue queue;
    BOOST_CHECK_THROW(queue.Pop(), std::out_of_range);
    BOOST_CHECK_THROW(queue.Front(), std::out_of_range);
    queue.Push("1");
    queue.Push("2");
    queue.Push("3");
    BOOST_TEST(queue.ToString() == "[1, 2, 3]");
    BOOST_TEST(queue.Front() == "1");
    BOOST_TEST(queue.Pop() == "1");
    queue.SaveBinary("boost_queue.bin");
    queue.SaveText("boost_queue.txt");
    Queue fromBinary;
    fromBinary.LoadBinary("boost_queue.bin");
    Queue fromText;
    fromText.LoadText("boost_queue.txt");
    BOOST_TEST(fromBinary.ToString() == "[2, 3]");
    BOOST_TEST(fromText.Front() == "2");
    BOOST_TEST(queue.Pop() == "2");
    BOOST_TEST(queue.Pop() == "3");
    queue.Push("again");
    BOOST_TEST(queue.Front() == "again");
    queue.Clear();
    BOOST_TEST(queue.Size() == 0);
}

BOOST_AUTO_TEST_SUITE_END()

// Хеш-таблицы

// Одна функция проверяет любую таблицу через ссылку на базовый класс
static void CheckTable(HashTable& table, HashTable& fromBinary, HashTable& fromText) {
    BOOST_TEST(table.ToString() == "{}");
    for (int i = 0; i < 500; i++) {
        table.Insert("key" + std::to_string(i), std::to_string(i));
    }
    table.Insert("key1", "one");  // замена значения
    BOOST_TEST(table.Size() == 500);
    std::string value;
    for (int i = 2; i < 500; i++) {
        BOOST_REQUIRE(table.Find("key" + std::to_string(i), value));
        BOOST_REQUIRE(value == std::to_string(i));
    }
    BOOST_TEST(table.Find("key1", value));
    BOOST_TEST(value == "one");
    BOOST_TEST(!table.Find("nope", value));
    BOOST_TEST(table.Contains("key0"));

    table.SaveBinary("boost_table.bin");
    table.SaveText("boost_table.txt");
    fromBinary.LoadBinary("boost_table.bin");
    fromText.LoadText("boost_table.txt");
    BOOST_TEST(fromBinary.Size() == 500);
    BOOST_TEST(fromText.Contains("key499"));

    for (int i = 0; i < 500; i++) {
        BOOST_REQUIRE(table.Remove("key" + std::to_string(i)));
    }
    BOOST_TEST(!table.Remove("key0"));
    BOOST_TEST(table.Size() == 0);
    table.Insert("k", "v");
    BOOST_TEST(table.ToString() == "{k: v}");
    table.Clear();
    BOOST_TEST(table.Size() == 0);
}

BOOST_AUTO_TEST_SUITE(HashTableTests)

BOOST_AUTO_TEST_CASE(chain) {
    ChainHashTable table;
    ChainHashTable fromBinary;
    ChainHashTable fromText;
    CheckTable(table, fromBinary, fromText);
    BOOST_TEST(table.Capacity() > 8);

    // удаление из середины цепочки: ключи с одинаковым остатком хеша по 8
    ChainHashTable small;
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
    BOOST_TEST(small.Remove(keys[1]));
    BOOST_TEST(small.Remove(keys[0]));
    BOOST_TEST(small.Remove(keys[2]));
}

BOOST_AUTO_TEST_CASE(cuckoo) {
    CuckooHashTable table;
    CuckooHashTable fromBinary;
    CuckooHashTable fromText;
    CheckTable(table, fromBinary, fromText);
    BOOST_TEST(table.Capacity() > 8);

    // ключи во второй таблице тоже меняются и удаляются
    CuckooHashTable second;
    for (int i = 0; i < 200; i++) {
        second.Insert(std::to_string(i), "old");
    }
    for (int i = 0; i < 200; i++) {
        second.Insert(std::to_string(i), "new");
    }
    std::string value;
    for (int i = 0; i < 200; i++) {
        BOOST_REQUIRE(second.Find(std::to_string(i), value));
        BOOST_REQUIRE(value == "new");
        BOOST_REQUIRE(second.Remove(std::to_string(i)));
    }
}

BOOST_AUTO_TEST_CASE(hash_functions) {
    BOOST_TEST(Hash1("ab") == 97U * 31U + 98U);
    BOOST_TEST(Hash2("") == 2166136261U);
}

BOOST_AUTO_TEST_SUITE_END()

// Дерево

BOOST_AUTO_TEST_SUITE(TreeTests)

BOOST_AUTO_TEST_CASE(empty_tree) {
    CompleteBinaryTree tree;
    BOOST_TEST(tree.Height() == 0);
    BOOST_TEST(tree.LevelOrder() == "");
    BOOST_TEST(tree.Draw() == "(пусто)");
    BOOST_TEST(!tree.Contains(1));
    BOOST_TEST(!tree.Remove(1));
    tree.SaveBinary("boost_tree_empty.bin");
    tree.SaveText("boost_tree_empty.txt");
    tree.LoadBinary("boost_tree_empty.bin");
    tree.LoadText("boost_tree_empty.txt");
    BOOST_TEST(tree.Size() == 0);
}

BOOST_AUTO_TEST_CASE(insert_traverse_draw) {
    CompleteBinaryTree tree;
    for (int value = 1; value <= 7; value++) {
        tree.Insert(value);
    }
    BOOST_TEST(tree.Height() == 3);
    BOOST_TEST(tree.LevelOrder() == "1 2 3 4 5 6 7");
    BOOST_TEST(tree.InOrder() == "4 2 5 1 6 3 7");
    BOOST_TEST(tree.PreOrder() == "1 2 4 5 3 6 7");
    BOOST_TEST(tree.PostOrder() == "4 5 2 6 7 3 1");
    BOOST_TEST(tree.Contains(7));
    BOOST_TEST(!tree.Contains(8));
    BOOST_TEST(tree.Draw() == "1\n|-- L: 2\n|   |-- L: 4\n|   `-- R: 5\n`-- R: 3\n    |-- L: 6\n    `-- R: 7");
}

BOOST_AUTO_TEST_CASE(remove_and_files) {
    CompleteBinaryTree tree;
    for (int value = 1; value <= 7; value++) {
        tree.Insert(value);
    }
    BOOST_TEST(tree.Remove(7));  // последний узел — правый ребёнок
    BOOST_TEST(tree.Remove(1));  // на место 1 встаёт 6
    BOOST_TEST(tree.LevelOrder() == "6 2 3 4 5");
    tree.SaveBinary("boost_tree.bin");
    tree.SaveText("boost_tree.txt");
    CompleteBinaryTree fromBinary;
    fromBinary.LoadBinary("boost_tree.bin");
    CompleteBinaryTree fromText;
    fromText.LoadText("boost_tree.txt");
    BOOST_TEST(fromBinary.Draw() == tree.Draw());
    BOOST_TEST(fromText.LevelOrder() == "6 2 3 4 5");
    for (const int value : {6, 2, 3, 4, 5}) {
        BOOST_TEST(tree.Remove(value));
    }
    BOOST_TEST(tree.Size() == 0);

    std::ofstream("boost_tree_bad.txt") << "1\nне число\n";
    BOOST_CHECK_THROW(tree.LoadText("boost_tree_bad.txt"), std::runtime_error);
    tree.Clear();
    BOOST_TEST(tree.Size() == 0);
}

BOOST_AUTO_TEST_SUITE_END()
