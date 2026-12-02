// Тесты GoogleTest для дерева и общих функций работы с файлами
#include <gtest/gtest.h>

#include <fstream>
#include <stdexcept>

#include "array.h"
#include "tree.h"

TEST(TreeTest, EmptyTree) {
    CompleteBinaryTree tree;
    EXPECT_EQ(tree.Size(), 0);
    EXPECT_EQ(tree.Height(), 0);
    EXPECT_EQ(tree.LevelOrder(), "");
    EXPECT_EQ(tree.Draw(), "(пусто)");
    EXPECT_FALSE(tree.Contains(1));
    EXPECT_FALSE(tree.Remove(1));
}

TEST(TreeTest, InsertAndTraversals) {
    CompleteBinaryTree tree;
    for (int value = 1; value <= 7; value++) {
        tree.Insert(value);
    }
    EXPECT_EQ(tree.Size(), 7);
    EXPECT_EQ(tree.Height(), 3);
    EXPECT_EQ(tree.LevelOrder(), "1 2 3 4 5 6 7");
    EXPECT_EQ(tree.InOrder(), "4 2 5 1 6 3 7");
    EXPECT_EQ(tree.PreOrder(), "1 2 4 5 3 6 7");
    EXPECT_EQ(tree.PostOrder(), "4 5 2 6 7 3 1");
    EXPECT_TRUE(tree.Contains(5));
    EXPECT_FALSE(tree.Contains(8));
}

TEST(TreeTest, Draw) {
    CompleteBinaryTree tree;
    for (int value = 1; value <= 4; value++) {
        tree.Insert(value);
    }
    EXPECT_EQ(tree.Draw(), "1\n|-- L: 2\n|   `-- L: 4\n`-- R: 3");
}

TEST(TreeTest, RemoveKeepsTreeComplete) {
    CompleteBinaryTree tree;
    for (int value = 1; value <= 7; value++) {
        tree.Insert(value);
    }
    EXPECT_TRUE(tree.Remove(2));  // на место 2 встаёт последний узел 7
    EXPECT_EQ(tree.LevelOrder(), "1 7 3 4 5 6");
    EXPECT_TRUE(tree.Remove(6));  // удаление последнего узла (левый ребёнок)
    EXPECT_EQ(tree.LevelOrder(), "1 7 3 4 5");
    EXPECT_FALSE(tree.Remove(42));
    tree.Insert(8);  // новый узел встаёт на освободившееся место
    EXPECT_EQ(tree.LevelOrder(), "1 7 3 4 5 8");
    EXPECT_TRUE(tree.Remove(1));
    EXPECT_TRUE(tree.Remove(8));
    EXPECT_TRUE(tree.Remove(7));
    EXPECT_TRUE(tree.Remove(3));
    EXPECT_TRUE(tree.Remove(5));
    EXPECT_TRUE(tree.Remove(4));  // удаление единственного узла
    EXPECT_EQ(tree.Size(), 0);
    tree.Insert(9);
    EXPECT_EQ(tree.LevelOrder(), "9");
}

TEST(TreeTest, Files) {
    CompleteBinaryTree tree;
    for (const int value : {10, -5, 0, 7}) {
        tree.Insert(value);
    }
    tree.SaveBinary("test_tree.bin");
    tree.SaveText("test_tree.txt");

    CompleteBinaryTree fromBinary;
    fromBinary.LoadBinary("test_tree.bin");
    CompleteBinaryTree fromText;
    fromText.LoadText("test_tree.txt");
    EXPECT_EQ(fromBinary.Draw(), tree.Draw());  // форма дерева та же
    EXPECT_EQ(fromText.LevelOrder(), "10 -5 0 7");

    CompleteBinaryTree empty;
    empty.SaveBinary("test_tree_empty.bin");
    empty.SaveText("test_tree_empty.txt");
    fromBinary.LoadBinary("test_tree_empty.bin");
    fromText.LoadText("test_tree_empty.txt");
    EXPECT_EQ(fromBinary.Size(), 0);
    EXPECT_EQ(fromText.Size(), 0);
}

TEST(TreeTest, BadTextFile) {
    std::ofstream("test_tree_bad.txt") << "1\nне число\n";
    CompleteBinaryTree tree;
    EXPECT_THROW(tree.LoadText("test_tree_bad.txt"), std::runtime_error);
}

// Ошибки при чтении файлов (общие для всех классов)

TEST(FileTest, MissingFile) {
    Array arr;
    EXPECT_THROW(arr.LoadBinary("no_such_file.bin"), std::runtime_error);
    EXPECT_THROW(arr.LoadText("no_such_file.txt"), std::runtime_error);
    EXPECT_THROW(arr.SaveText("no_such_dir/file.txt"), std::runtime_error);
}

TEST(FileTest, BrokenTextFile) {
    Array arr;
    std::ofstream("test_bad1.txt") << "abc\n";  // в первой строке не число
    EXPECT_THROW(arr.LoadText("test_bad1.txt"), std::runtime_error);
    std::ofstream("test_bad2.txt") << "3\nx\n";  // строк меньше, чем обещано
    EXPECT_THROW(arr.LoadText("test_bad2.txt"), std::runtime_error);
    std::ofstream("test_bad3.txt") << "2\r\na\r\nb\r\n";  // файл из Windows читается нормально
    arr.LoadText("test_bad3.txt");
    EXPECT_EQ(arr.ToString(), "[a, b]");
}

// Записывает в бинарный файл два числа и строку — так можно собрать испорченный файл
static void WriteBrokenFile(const std::string& filename, int count, int length, const std::string& text) {
    std::ofstream out(filename, std::ios::binary);
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    out.write(reinterpret_cast<const char*>(&length), sizeof(length));
    out << text;
}

TEST(FileTest, BrokenBinaryFile) {
    Array arr;
    std::ofstream("test_bad1.bin") << "ab";  // меньше 4 байт — количество не прочитать
    EXPECT_THROW(arr.LoadBinary("test_bad1.bin"), std::runtime_error);

    WriteBrokenFile("test_bad2.bin", 1, 5, "he");  // обещано 5 символов, а есть 2
    EXPECT_THROW(arr.LoadBinary("test_bad2.bin"), std::runtime_error);

    WriteBrokenFile("test_bad3.bin", 1, -5, "");  // отрицательная длина строки
    EXPECT_THROW(arr.LoadBinary("test_bad3.bin"), std::runtime_error);
}
