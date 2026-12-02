#include <benchmark/benchmark.h>

#include <string>

#include "array.h"
#include "doubly_list.h"
#include "forward_list.h"
#include "hash_table.h"
#include "queue.h"
#include "stack.h"
#include "tree.h"

// Добавление n элементов в конец массива
static void BM_ArrayPushBack(benchmark::State& state) {
    const int n = static_cast<int>(state.range(0));
    for (auto _ : state) {
        Array arr;
        for (int i = 0; i < n; i++) {
            arr.PushBack("x");
        }
    }
}
BENCHMARK(BM_ArrayPushBack)->Arg(1000)->Arg(10000)->Arg(100000);

// Удаление всех элементов с конца
static void BM_ForwardListPopBack(benchmark::State& state) {
    const int n = static_cast<int>(state.range(0));
    for (auto _ : state) {
        ForwardList list;
        for (int i = 0; i < n; i++) {
            list.PushBack("x");
        }
        while (list.Size() > 0) {
            list.PopBack();
        }
    }
}
BENCHMARK(BM_ForwardListPopBack)->Arg(1000)->Arg(2000)->Arg(4000);

static void BM_DoublyListPopBack(benchmark::State& state) {
    const int n = static_cast<int>(state.range(0));
    for (auto _ : state) {
        DoublyList list;
        for (int i = 0; i < n; i++) {
            list.PushBack("x");
        }
        while (list.Size() > 0) {
            list.PopBack();
        }
    }
}
BENCHMARK(BM_DoublyListPopBack)->Arg(1000)->Arg(2000)->Arg(4000);

static void BM_StackPushPop(benchmark::State& state) {
    const int n = static_cast<int>(state.range(0));
    for (auto _ : state) {
        Stack stack;
        for (int i = 0; i < n; i++) {
            stack.Push("x");
        }
        while (stack.Size() > 0) {
            stack.Pop();
        }
    }
}
BENCHMARK(BM_StackPushPop)->Arg(1000)->Arg(10000)->Arg(100000);

static void BM_QueuePushPop(benchmark::State& state) {
    const int n = static_cast<int>(state.range(0));
    for (auto _ : state) {
        Queue queue;
        for (int i = 0; i < n; i++) {
            queue.Push("x");
        }
        while (queue.Size() > 0) {
            queue.Pop();
        }
    }
}
BENCHMARK(BM_QueuePushPop)->Arg(1000)->Arg(10000)->Arg(100000);

// Вставка n разных ключей в хеш-таблицу
static void BM_ChainInsert(benchmark::State& state) {
    const int n = static_cast<int>(state.range(0));
    for (auto _ : state) {
        ChainHashTable table;
        for (int i = 0; i < n; i++) {
            table.Insert("key" + std::to_string(i), "v");
        }
    }
}
BENCHMARK(BM_ChainInsert)->Arg(1000)->Arg(10000)->Arg(100000);

static void BM_CuckooInsert(benchmark::State& state) {
    const int n = static_cast<int>(state.range(0));
    for (auto _ : state) {
        CuckooHashTable table;
        for (int i = 0; i < n; i++) {
            table.Insert("key" + std::to_string(i), "v");
        }
    }
}
BENCHMARK(BM_CuckooInsert)->Arg(1000)->Arg(10000)->Arg(100000);

// Поиск одного ключа в таблице из n элементов
static void BM_ChainFind(benchmark::State& state) {
    const int n = static_cast<int>(state.range(0));
    ChainHashTable table;
    for (int i = 0; i < n; i++) {
        table.Insert("key" + std::to_string(i), "v");
    }
    std::string value;
    for (auto _ : state) {
        benchmark::DoNotOptimize(table.Find("key500", value));
    }
}
BENCHMARK(BM_ChainFind)->Arg(1000)->Arg(10000)->Arg(100000);

static void BM_CuckooFind(benchmark::State& state) {
    const int n = static_cast<int>(state.range(0));
    CuckooHashTable table;
    for (int i = 0; i < n; i++) {
        table.Insert("key" + std::to_string(i), "v");
    }
    std::string value;
    for (auto _ : state) {
        benchmark::DoNotOptimize(table.Find("key500", value));
    }
}
BENCHMARK(BM_CuckooFind)->Arg(1000)->Arg(10000)->Arg(100000);

// Вставка в дерево ищет свободное место обходом в ширину
static void BM_TreeInsert(benchmark::State& state) {
    const int n = static_cast<int>(state.range(0));
    for (auto _ : state) {
        CompleteBinaryTree tree;
        for (int i = 0; i < n; i++) {
            tree.Insert(i);
        }
    }
}
BENCHMARK(BM_TreeInsert)->Arg(1000)->Arg(2000)->Arg(4000);

// Сохранение массива из 10000 строк в бинарный и текстовый файл
static void BM_SaveBinary(benchmark::State& state) {
    Array arr;
    for (int i = 0; i < 10000; i++) {
        arr.PushBack("key" + std::to_string(i));
    }
    for (auto _ : state) {
        arr.SaveBinary("bench.bin");
    }
}
BENCHMARK(BM_SaveBinary);

static void BM_SaveText(benchmark::State& state) {
    Array arr;
    for (int i = 0; i < 10000; i++) {
        arr.PushBack("key" + std::to_string(i));
    }
    for (auto _ : state) {
        arr.SaveText("bench.txt");
    }
}
BENCHMARK(BM_SaveText);

BENCHMARK_MAIN();
