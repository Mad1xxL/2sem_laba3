package structures

import (
	"strconv"
	"strings"
)

// treeNode — узел дерева
type treeNode struct {
	data  int
	left  *treeNode
	right *treeNode
}

// CompleteBinaryTree — все уровни, кроме последнего, заполнены полностью,
// последний уровень заполняется слева направо
type CompleteBinaryTree struct {
	root *treeNode
	size int
}

// NewCompleteBinaryTree создаёт пустое дерево
func NewCompleteBinaryTree() *CompleteBinaryTree {
	return &CompleteBinaryTree{}
}

// collectLevels — обход в ширину, как в ЛР1: узлы по уровням.
// Срез работает как очередь: берём узел с позиции head, детей дописываем в конец
func (tree *CompleteBinaryTree) collectLevels() []*treeNode {
	if tree.root == nil {
		return nil
	}
	order := []*treeNode{tree.root}
	for head := 0; head < len(order); head++ {
		cur := order[head]
		if cur.left != nil {
			order = append(order, cur.left)
		}
		if cur.right != nil {
			order = append(order, cur.right)
		}
	}
	return order
}

// Insert ставит новый узел на первое свободное место по уровням слева направо
func (tree *CompleteBinaryTree) Insert(value int) {
	node := &treeNode{data: value}
	tree.size++
	if tree.root == nil {
		tree.root = node
		return
	}
	for _, cur := range tree.collectLevels() {
		if cur.left == nil {
			cur.left = node
			return
		}
		if cur.right == nil {
			cur.right = node
			return
		}
	}
}

// Remove ставит на место удаляемого значения значение последнего узла,
// а последний узел убирает. Так дерево остаётся Complete
func (tree *CompleteBinaryTree) Remove(value int) bool {
	order := tree.collectLevels()
	var target *treeNode
	for _, cur := range order {
		if cur.data == value {
			target = cur
			break
		}
	}
	if target == nil {
		return false
	}
	count := len(order)
	last := order[count-1]
	target.data = last.data
	if count == 1 {
		tree.root = nil
	} else {
		// в срезе по уровням родитель узла с номером k стоит на месте (k - 1) / 2
		parent := order[(count-2)/2]
		if parent.right == last {
			parent.right = nil
		} else {
			parent.left = nil
		}
	}
	tree.size--
	return true
}

// Clear удаляет все узлы
func (tree *CompleteBinaryTree) Clear() {
	tree.root = nil
	tree.size = 0
}

// Contains — есть ли значение в дереве
func (tree *CompleteBinaryTree) Contains(value int) bool {
	for _, cur := range tree.collectLevels() {
		if cur.data == value {
			return true
		}
	}
	return false
}

// Size — количество узлов
func (tree *CompleteBinaryTree) Size() int {
	return tree.size
}

// Height — на каждом следующем уровне узлов в 2 раза больше,
// поэтому высота = сколько раз size можно разделить на 2
func (tree *CompleteBinaryTree) Height() int {
	height := 0
	for n := tree.size; n > 0; n /= 2 {
		height++
	}
	return height
}

// values — значения узлов по уровням
func (tree *CompleteBinaryTree) values() []int {
	order := tree.collectLevels()
	values := make([]int, len(order))
	for i, cur := range order {
		values[i] = cur.data
	}
	return values
}

// joinInts — числа через пробел
func joinInts(values []int) string {
	parts := make([]string, len(values))
	for i, value := range values {
		parts[i] = strconv.Itoa(value)
	}
	return strings.Join(parts, " ")
}

// LevelOrder — обход в ширину
func (tree *CompleteBinaryTree) LevelOrder() string {
	return joinInts(tree.values())
}

// InOrder — левое поддерево, корень, правое
func (tree *CompleteBinaryTree) InOrder() string {
	var values []int
	var walk func(node *treeNode)
	walk = func(node *treeNode) {
		if node != nil {
			walk(node.left)
			values = append(values, node.data)
			walk(node.right)
		}
	}
	walk(tree.root)
	return joinInts(values)
}

// PreOrder — корень, левое, правое
func (tree *CompleteBinaryTree) PreOrder() string {
	var values []int
	var walk func(node *treeNode)
	walk = func(node *treeNode) {
		if node != nil {
			values = append(values, node.data)
			walk(node.left)
			walk(node.right)
		}
	}
	walk(tree.root)
	return joinInts(values)
}

// PostOrder — левое, правое, корень
func (tree *CompleteBinaryTree) PostOrder() string {
	var values []int
	var walk func(node *treeNode)
	walk = func(node *treeNode) {
		if node != nil {
			walk(node.left)
			walk(node.right)
			values = append(values, node.data)
		}
	}
	walk(tree.root)
	return joinInts(values)
}

// Draw — рисунок дерева, как в ЛР1
func (tree *CompleteBinaryTree) Draw() string {
	if tree.root == nil {
		return "(пусто)"
	}
	var b strings.Builder
	b.WriteString(strconv.Itoa(tree.root.data) + "\n")
	var draw func(node *treeNode, prefix string, last bool, side string)
	draw = func(node *treeNode, prefix string, last bool, side string) {
		if node == nil {
			return
		}
		branch, childPrefix := "|-- ", prefix+"|   "
		if last {
			branch, childPrefix = "`-- ", prefix+"    "
		}
		b.WriteString(prefix + branch + side + strconv.Itoa(node.data) + "\n")
		draw(node.left, childPrefix, node.right == nil, "L: ")
		draw(node.right, childPrefix, true, "R: ")
	}
	draw(tree.root.left, "", tree.root.right == nil, "L: ")
	draw(tree.root.right, "", true, "R: ")
	return strings.TrimSuffix(b.String(), "\n")
}

// ---------- Работа с файлами ----------
// Узлы пишутся по уровням. Если вставлять их в том же порядке,
// каждый узел встанет на своё прежнее место

func (tree *CompleteBinaryTree) items() []string {
	values := tree.values()
	items := make([]string, len(values))
	for i, value := range values {
		items[i] = strconv.Itoa(value)
	}
	return items
}

func (tree *CompleteBinaryTree) fill(items []string, err error) error {
	if err != nil {
		return err
	}
	tree.Clear()
	for _, item := range items {
		value, err := strconv.Atoi(item)
		if err != nil {
			return ErrBadFile
		}
		tree.Insert(value)
	}
	return nil
}

// SaveBinary сохраняет дерево в бинарный файл
func (tree *CompleteBinaryTree) SaveBinary(filename string) error {
	return saveBinary(filename, tree.items())
}

// LoadBinary загружает дерево из бинарного файла
func (tree *CompleteBinaryTree) LoadBinary(filename string) error {
	items, err := loadBinary(filename)
	return tree.fill(items, err)
}

// SaveText сохраняет дерево в текстовый файл
func (tree *CompleteBinaryTree) SaveText(filename string) error {
	return saveText(filename, tree.items())
}

// LoadText загружает дерево из текстового файла
func (tree *CompleteBinaryTree) LoadText(filename string) error {
	items, err := loadText(filename)
	return tree.fill(items, err)
}
