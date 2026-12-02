#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

#include "array.h"
#include "doubly_list.h"
#include "forward_list.h"
#include "hash_table.h"
#include "queue.h"
#include "stack.h"
#include "tree.h"

using namespace std;

namespace {

void ShowArray() {
    cout << "\n===== Array =====\n";
    Array arr;
    arr.PushBack("a");
    arr.PushBack("b");
    arr.PushBack("c");
    arr.Insert(1, "x");
    cout << "PushBack a b c, Insert(1, x): " << arr.ToString() << "\n";
    cout << "Get(2) = " << arr.Get(2) << ", Find(c) = " << arr.Find("c") << "\n";
    cout << "Remove(1) -> " << arr.Remove(1) << ": " << arr.ToString() << "\n";
    try {
        arr.Get(10);
    } catch (const out_of_range& error) {
        cout << "Get(10): ошибка — " << error.what() << "\n";
    }
    arr.SaveBinary("data/array.bin");
    arr.SaveText("data/array.txt");
    Array loaded;
    loaded.LoadBinary("data/array.bin");
    cout << "Сохранили и загрузили из файла: " << loaded.ToString() << "\n";
}

void ShowForwardList() {
    cout << "\n===== ForwardList (односвязный) =====\n";
    ForwardList list;
    list.PushBack("b");
    list.PushBack("c");
    list.PushFront("a");
    list.InsertAfter("c", "d");
    cout << "PushBack b c, PushFront a, InsertAfter(c, d): " << list.ToString() << "\n";
    cout << "PopFront -> " << list.PopFront() << ": " << list.ToString() << "\n";
    cout << "PopBack -> " << list.PopBack() << ": " << list.ToString() << "\n";
    cout << "RemoveAfter(b) -> " << list.RemoveAfter("b") << ": " << list.ToString() << "\n";
    list.SaveText("data/forward_list.txt");
    ForwardList loaded;
    loaded.LoadText("data/forward_list.txt");
    cout << "Сохранили и загрузили из файла: " << loaded.ToString() << "\n";
}

void ShowDoublyList() {
    cout << "\n===== DoublyList (двусвязный) =====\n";
    DoublyList list;
    list.PushBack("a");
    list.PushBack("b");
    list.PushBack("c");
    list.InsertBefore("c", "x");
    cout << "PushBack a b c, InsertBefore(c, x): " << list.ToString() << "\n";
    cout << "Обратный порядок: " << list.ToStringReverse() << "\n";
    cout << "RemoveBefore(c) -> " << list.RemoveBefore("c") << ": " << list.ToString() << "\n";
    cout << "PopBack -> " << list.PopBack() << ": " << list.ToString() << "\n";
    list.SaveBinary("data/doubly_list.bin");
    DoublyList loaded;
    loaded.LoadBinary("data/doubly_list.bin");
    cout << "Сохранили и загрузили из файла: " << loaded.ToString() << "\n";
}

void ShowStackAndQueue() {
    cout << "\n===== Stack и Queue =====\n";
    Stack stack;
    Queue queue;
    for (const string value : {"1", "2", "3"}) {
        stack.Push(value);
        queue.Push(value);
    }
    cout << "Stack после Push 1 2 3: " << stack.ToString() << "\n";
    cout << "Stack.Pop -> " << stack.Pop() << " (последний пришёл — первый ушёл)\n";
    cout << "Queue после Push 1 2 3: " << queue.ToString() << "\n";
    cout << "Queue.Pop -> " << queue.Pop() << " (первый пришёл — первый ушёл)\n";
    stack.SaveText("data/stack.txt");
    queue.SaveText("data/queue.txt");
}

// Функция принимает ссылку на базовый класс HashTable,
// поэтому работает с любой хеш-таблицей (полиморфизм)
void FillTable(HashTable& table, const string& name) {
    table.Insert("apple", "1");
    table.Insert("banana", "2");
    table.Insert("cherry", "3");
    table.Insert("apple", "100");  // такой ключ уже есть — значение заменится
    string value;
    table.Find("banana", value);
    cout << name << ": " << table.ToString() << "\n";
    cout << "  Find(banana) = " << value << ", Remove(cherry) = " << (table.Remove("cherry") ? "true" : "false")
         << ", Contains(cherry) = " << (table.Contains("cherry") ? "true" : "false") << "\n";
}

void ShowHashTables() {
    cout << "\n===== Хеш-таблицы =====\n";
    ChainHashTable chain;
    CuckooHashTable cuckoo;
    FillTable(chain, "Метод цепочек");
    FillTable(cuckoo, "Метод кукушки");
    chain.SaveBinary("data/chain.bin");
    cuckoo.SaveText("data/cuckoo.txt");
}

void ShowTree() {
    cout << "\n===== CompleteBinaryTree =====\n";
    CompleteBinaryTree tree;
    for (int value = 1; value <= 7; value++) {
        tree.Insert(value);
    }
    cout << tree.Draw() << "\n";
    cout << "В ширину: " << tree.LevelOrder() << "\n";
    cout << "InOrder: " << tree.InOrder() << ", PreOrder: " << tree.PreOrder() << ", PostOrder: " << tree.PostOrder()
         << "\n";
    tree.Remove(2);
    cout << "Remove(2) — на его место встаёт последний узел 7: " << tree.LevelOrder() << "\n";
    cout << "Height = " << tree.Height() << ", Size = " << tree.Size() << "\n";
    tree.SaveBinary("data/tree.bin");
    CompleteBinaryTree loaded;
    loaded.LoadBinary("data/tree.bin");
    cout << "Сохранили и загрузили из файла: " << loaded.LevelOrder() << "\n";
}

}

int main() {
    try {
        filesystem::create_directories("data");
        ShowArray();
        ShowForwardList();
        ShowDoublyList();
        ShowStackAndQueue();
        ShowHashTables();
        ShowTree();
    } catch (const exception& error) {
        cout << "Ошибка: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
