#include "tree.h"

#include <stdexcept>

#include "file_io.h"

using namespace std;

CompleteBinaryTree::CompleteBinaryTree() : root_(nullptr), size_(0) {}

CompleteBinaryTree::~CompleteBinaryTree() {
    Clear();
}

// Обход в ширину
int CompleteBinaryTree::CollectLevels(Node** order) const {
    if (root_ == nullptr) {
        return 0;
    }
    int head = 0;
    int tail = 0;
    order[tail++] = root_;
    while (head < tail) {
        const Node* cur = order[head++];
        if (cur->left != nullptr) {
            order[tail++] = cur->left;
        }
        if (cur->right != nullptr) {
            order[tail++] = cur->right;
        }
    }
    return tail;
}

// Добавление и удаление

// Новый узел встаёт на первое свободное место по уровням слева направо,
// поэтому дерево остаётся Complete
void CompleteBinaryTree::Insert(int value) {
    if (root_ == nullptr) {
        root_ = new Node{value, nullptr, nullptr};
        size_ = 1;
        return;
    }
    Node** order = new Node*[size_];
    const int count = CollectLevels(order);
    for (int i = 0; i < count; i++) {
        if (order[i]->left == nullptr) {
            order[i]->left = new Node{value, nullptr, nullptr};
            break;
        }
        if (order[i]->right == nullptr) {
            order[i]->right = new Node{value, nullptr, nullptr};
            break;
        }
    }
    delete[] order;
    size_++;
}

// Удаление
bool CompleteBinaryTree::Remove(int value) {
    if (root_ == nullptr) {
        return false;
    }
    Node** order = new Node*[size_];
    const int count = CollectLevels(order);

    Node* target = nullptr;
    for (int i = 0; i < count; i++) {
        if (order[i]->data == value) {
            target = order[i];
            break;
        }
    }
    if (target == nullptr) {
        delete[] order;
        return false;
    }

    const Node* last = order[count - 1];
    target->data = last->data;
    if (count == 1) {
        root_ = nullptr;
    } else {
        // в массиве по уровням родитель узла с номером k стоит на месте (k - 1) / 2
        Node* parent = order[(count - 2) / 2];
        if (parent->right == last) {
            parent->right = nullptr;
        } else {
            parent->left = nullptr;
        }
    }
    delete last;
    delete[] order;
    size_--;
    return true;
}

void CompleteBinaryTree::FreeNodes(Node* node) {
    if (node == nullptr) {
        return;
    }
    FreeNodes(node->left);
    FreeNodes(node->right);
    delete node;
}

void CompleteBinaryTree::Clear() {
    FreeNodes(root_);
    root_ = nullptr;
    size_ = 0;
}

// Поиск и свойства

bool CompleteBinaryTree::Contains(int value) const {
    if (root_ == nullptr) {
        return false;
    }
    Node** order = new Node*[size_];
    const int count = CollectLevels(order);
    bool found = false;
    for (int i = 0; i < count; i++) {
        if (order[i]->data == value) {
            found = true;
            break;
        }
    }
    delete[] order;
    return found;
}

int CompleteBinaryTree::Size() const {
    return size_;
}

// На каждом следующем уровне узлов в 2 раза больше,
// поэтому высота = сколько раз size можно разделить на 2
int CompleteBinaryTree::Height() const {
    int height = 0;
    for (int n = size_; n > 0; n /= 2) {
        height++;
    }
    return height;
}

// Обходы

string CompleteBinaryTree::LevelOrder() const {
    if (root_ == nullptr) {
        return "";
    }
    Node** order = new Node*[size_];
    const int count = CollectLevels(order);
    string result;
    for (int i = 0; i < count; i++) {
        if (i > 0) {
            result += ' ';
        }
        result += to_string(order[i]->data);
    }
    delete[] order;
    return result;
}

namespace {

// Число дописывается к строке через пробел
void AddNumber(string& result, int value) {
    if (!result.empty()) {
        result += ' ';
    }
    result += to_string(value);
}

} 

void CompleteBinaryTree::InOrder(const Node* node, string& result) {
    if (node != nullptr) {
        InOrder(node->left, result);
        AddNumber(result, node->data);
        InOrder(node->right, result);
    }
}

void CompleteBinaryTree::PreOrder(const Node* node, string& result) {
    if (node != nullptr) {
        AddNumber(result, node->data);
        PreOrder(node->left, result);
        PreOrder(node->right, result);
    }
}

void CompleteBinaryTree::PostOrder(const Node* node, string& result) {
    if (node != nullptr) {
        PostOrder(node->left, result);
        PostOrder(node->right, result);
        AddNumber(result, node->data);
    }
}

string CompleteBinaryTree::InOrder() const {
    string result;
    InOrder(root_, result);
    return result;
}

string CompleteBinaryTree::PreOrder() const {
    string result;
    PreOrder(root_, result);
    return result;
}

string CompleteBinaryTree::PostOrder() const {
    string result;
    PostOrder(root_, result);
    return result;
}

void CompleteBinaryTree::DrawNode(const Node* node, const string& prefix, bool last, const string& side,
                                  string& result) {
    if (node == nullptr) {
        return;
    }
    result += prefix + (last ? "`-- " : "|-- ") + side + to_string(node->data) + "\n";
    const string childPrefix = prefix + (last ? "    " : "|   ");
    DrawNode(node->left, childPrefix, node->right == nullptr, "L: ", result);
    DrawNode(node->right, childPrefix, true, "R: ", result);
}


string CompleteBinaryTree::Draw() const {
    if (root_ == nullptr) {
        return "(пусто)";
    }
    string result = to_string(root_->data) + "\n";
    DrawNode(root_->left, "", root_->right == nullptr, "L: ", result);
    DrawNode(root_->right, "", true, "R: ", result);
    result.pop_back();  // убираем последний перевод строки
    return result;
}

// Работа с файлами
// Узлы пишутся по уровням. Если вставлять их в том же порядке,
// каждый узел встанет на своё прежнее место — дерево получится таким же

void CompleteBinaryTree::SaveBinary(const string& filename) const {
    ofstream out = OpenForWrite(filename);
    WriteInt(out, size_);
    if (root_ == nullptr) {
        return;
    }
    Node** order = new Node*[size_];
    const int count = CollectLevels(order);
    for (int i = 0; i < count; i++) {
        WriteInt(out, order[i]->data);
    }
    delete[] order;
}

void CompleteBinaryTree::LoadBinary(const string& filename) {
    ifstream in = OpenForRead(filename);
    Clear();
    const int count = ReadInt(in);
    for (int i = 0; i < count; i++) {
        Insert(ReadInt(in));
    }
}

void CompleteBinaryTree::SaveText(const string& filename) const {
    ofstream out = OpenForWrite(filename);
    out << size_ << "\n";
    if (root_ == nullptr) {
        return;
    }
    Node** order = new Node*[size_];
    const int count = CollectLevels(order);
    for (int i = 0; i < count; i++) {
        out << order[i]->data << "\n";
    }
    delete[] order;
}

void CompleteBinaryTree::LoadText(const string& filename) {
    ifstream in = OpenForRead(filename);
    Clear();
    const int count = ReadCount(in);
    for (int i = 0; i < count; i++) {
        const string line = ReadLine(in);
        try {
            Insert(stoi(line));
        } catch (const logic_error&) {  // stoi бросает invalid_argument или out_of_range
            throw runtime_error("файл повреждён: '" + line + "' не число");
        }
    }
}
