// Тесты GoogleTest для стека и очереди
#include <gtest/gtest.h>

#include <stdexcept>

#include "queue.h"
#include "stack.h"

TEST(StackTest, LastInFirstOut) {
    Stack stack;
    stack.Push("1");
    stack.Push("2");
    stack.Push("3");
    EXPECT_EQ(stack.Size(), 3);
    EXPECT_EQ(stack.Peek(), "3");
    EXPECT_EQ(stack.ToString(), "[3 | 2 | 1]");
    EXPECT_EQ(stack.Pop(), "3");
    EXPECT_EQ(stack.Pop(), "2");
    EXPECT_EQ(stack.Pop(), "1");
    EXPECT_THROW(stack.Pop(), std::out_of_range);
    EXPECT_THROW(stack.Peek(), std::out_of_range);
}

TEST(StackTest, Clear) {
    Stack stack;
    stack.Push("1");
    stack.Push("2");
    stack.Clear();
    EXPECT_EQ(stack.Size(), 0);
    EXPECT_EQ(stack.ToString(), "[]");
}

TEST(StackTest, FilesKeepTop) {
    Stack stack;
    stack.Push("bottom");
    stack.Push("top");
    stack.SaveBinary("test_stack.bin");
    stack.SaveText("test_stack.txt");

    Stack fromBinary;
    fromBinary.LoadBinary("test_stack.bin");
    EXPECT_EQ(fromBinary.Peek(), "top");  // вершина осталась вершиной
    Stack fromText;
    fromText.LoadText("test_stack.txt");
    EXPECT_EQ(fromText.ToString(), "[top | bottom]");
}

TEST(QueueTest, FirstInFirstOut) {
    Queue queue;
    queue.Push("1");
    queue.Push("2");
    queue.Push("3");
    EXPECT_EQ(queue.Front(), "1");
    EXPECT_EQ(queue.ToString(), "[1, 2, 3]");
    EXPECT_EQ(queue.Pop(), "1");
    EXPECT_EQ(queue.Pop(), "2");
    EXPECT_EQ(queue.Pop(), "3");
    EXPECT_EQ(queue.Size(), 0);
    EXPECT_THROW(queue.Pop(), std::out_of_range);
    EXPECT_THROW(queue.Front(), std::out_of_range);
    queue.Push("again");  // после опустошения очередь снова работает
    EXPECT_EQ(queue.Front(), "again");
}

TEST(QueueTest, ClearAndFiles) {
    Queue queue;
    queue.Push("a");
    queue.Push("b");
    queue.SaveBinary("test_queue.bin");
    queue.SaveText("test_queue.txt");
    queue.Clear();
    EXPECT_EQ(queue.Size(), 0);

    Queue fromBinary;
    fromBinary.LoadBinary("test_queue.bin");
    Queue fromText;
    fromText.LoadText("test_queue.txt");
    EXPECT_EQ(fromBinary.ToString(), "[a, b]");
    EXPECT_EQ(fromText.Front(), "a");
}
