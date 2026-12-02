// Тесты GoogleTest для односвязного и двусвязного списков
#include <gtest/gtest.h>

#include <stdexcept>

#include "doubly_list.h"
#include "forward_list.h"

// ForwardList

TEST(ForwardListTest, PushAndPop) {
    ForwardList list;
    EXPECT_EQ(list.ToString(), "[]");
    list.PushBack("b");
    list.PushFront("a");
    list.PushBack("c");
    EXPECT_EQ(list.ToString(), "[a -> b -> c]");
    EXPECT_EQ(list.Size(), 3);
    EXPECT_EQ(list.PopFront(), "a");  // Pop возвращает удалённое значение
    EXPECT_EQ(list.PopBack(), "c");
    EXPECT_EQ(list.PopBack(), "b");
    EXPECT_THROW(list.PopFront(), std::out_of_range);
    EXPECT_THROW(list.PopBack(), std::out_of_range);
    list.PushFront("x");  // в пустой список
    EXPECT_EQ(list.ToString(), "[x]");
}

TEST(ForwardListTest, InsertBeforeAndAfter) {
    ForwardList list;
    list.PushBack("b");
    list.PushBack("d");
    EXPECT_TRUE(list.InsertBefore("b", "a"));  // перед головой
    EXPECT_TRUE(list.InsertBefore("d", "c"));
    EXPECT_TRUE(list.InsertAfter("d", "e"));   // после хвоста
    EXPECT_TRUE(list.InsertAfter("a", "a2"));
    EXPECT_FALSE(list.InsertBefore("zzz", "x"));
    EXPECT_FALSE(list.InsertAfter("zzz", "x"));
    EXPECT_EQ(list.ToString(), "[a -> a2 -> b -> c -> d -> e]");
}

TEST(ForwardListTest, RemoveBeforeAfterValue) {
    ForwardList list;
    for (const std::string value : {"a", "b", "c", "d"}) {
        list.PushBack(value);
    }
    EXPECT_EQ(list.RemoveBefore("c"), "b");
    EXPECT_EQ(list.RemoveAfter("c"), "d");  // удалили хвост
    EXPECT_EQ(list.RemoveBefore("c"), "a");  // удалили голову
    EXPECT_THROW(list.RemoveBefore("c"), std::out_of_range);
    EXPECT_THROW(list.RemoveAfter("c"), std::out_of_range);
    EXPECT_THROW(list.RemoveAfter("zzz"), std::out_of_range);
    list.PushBack("e");
    EXPECT_TRUE(list.RemoveValue("e"));
    EXPECT_FALSE(list.RemoveValue("zzz"));
    EXPECT_EQ(list.ToString(), "[c]");
}

TEST(ForwardListTest, Search) {
    ForwardList list;
    list.PushBack("a");
    list.PushBack("b");
    EXPECT_EQ(list.Get(1), "b");
    EXPECT_THROW(list.Get(2), std::out_of_range);
    EXPECT_EQ(list.Find("b"), 1);
    EXPECT_EQ(list.Find("zzz"), -1);
    EXPECT_TRUE(list.Contains("a"));
    EXPECT_FALSE(list.Contains("zzz"));
}

TEST(ForwardListTest, Files) {
    ForwardList list;
    list.PushBack("a");
    list.PushBack("b");
    list.SaveBinary("test_flist.bin");
    list.SaveText("test_flist.txt");

    ForwardList fromBinary;
    fromBinary.LoadBinary("test_flist.bin");
    ForwardList fromText;
    fromText.LoadText("test_flist.txt");
    EXPECT_EQ(fromBinary.ToString(), "[a -> b]");
    EXPECT_EQ(fromText.ToString(), "[a -> b]");
}

// DoublyList

TEST(DoublyListTest, PushAndPop) {
    DoublyList list;
    list.PushBack("b");
    list.PushFront("a");
    list.PushBack("c");
    EXPECT_EQ(list.ToString(), "[a <-> b <-> c]");
    EXPECT_EQ(list.ToStringReverse(), "[c <-> b <-> a]");
    EXPECT_EQ(list.PopFront(), "a");
    EXPECT_EQ(list.PopBack(), "c");
    EXPECT_EQ(list.PopBack(), "b");
    EXPECT_EQ(list.Size(), 0);
    EXPECT_THROW(list.PopFront(), std::out_of_range);
    EXPECT_THROW(list.PopBack(), std::out_of_range);
}

TEST(DoublyListTest, InsertBeforeAndAfter) {
    DoublyList list;
    list.PushBack("b");
    list.PushBack("d");
    EXPECT_TRUE(list.InsertBefore("b", "a"));
    EXPECT_TRUE(list.InsertBefore("d", "c"));
    EXPECT_TRUE(list.InsertAfter("d", "e"));
    EXPECT_FALSE(list.InsertBefore("zzz", "x"));
    EXPECT_FALSE(list.InsertAfter("zzz", "x"));
    EXPECT_EQ(list.ToString(), "[a <-> b <-> c <-> d <-> e]");
    EXPECT_EQ(list.ToStringReverse(), "[e <-> d <-> c <-> b <-> a]");
}

TEST(DoublyListTest, RemoveBeforeAfterValue) {
    DoublyList list;
    for (const std::string value : {"a", "b", "c", "d"}) {
        list.PushBack(value);
    }
    EXPECT_EQ(list.RemoveBefore("c"), "b");
    EXPECT_EQ(list.RemoveAfter("c"), "d");
    EXPECT_EQ(list.RemoveBefore("c"), "a");
    EXPECT_THROW(list.RemoveBefore("c"), std::out_of_range);
    EXPECT_THROW(list.RemoveAfter("c"), std::out_of_range);
    EXPECT_THROW(list.RemoveBefore("zzz"), std::out_of_range);
    EXPECT_TRUE(list.RemoveValue("c"));
    EXPECT_FALSE(list.RemoveValue("c"));
    EXPECT_EQ(list.ToString(), "[]");
}

TEST(DoublyListTest, Search) {
    DoublyList list;
    list.PushBack("a");
    list.PushBack("b");
    EXPECT_EQ(list.Get(1), "b");
    EXPECT_THROW(list.Get(-1), std::out_of_range);
    EXPECT_EQ(list.Find("b"), 1);
    EXPECT_EQ(list.Find("zzz"), -1);
    EXPECT_TRUE(list.Contains("a"));
}

TEST(DoublyListTest, Files) {
    DoublyList list;
    list.PushBack("a");
    list.PushBack("b");
    list.SaveBinary("test_dlist.bin");
    list.SaveText("test_dlist.txt");

    DoublyList fromBinary;
    fromBinary.LoadBinary("test_dlist.bin");
    DoublyList fromText;
    fromText.LoadText("test_dlist.txt");
    EXPECT_EQ(fromBinary.ToString(), "[a <-> b]");
    EXPECT_EQ(fromText.ToStringReverse(), "[b <-> a]");  // ссылки prev тоже восстановились
}
