package structures

import "strings"

// dNode — узел двусвязного списка
type dNode struct {
	data string
	prev *dNode
	next *dNode
}

// DoublyList — двусвязный список: узел знает и следующий, и предыдущий
type DoublyList struct {
	head *dNode
	tail *dNode
	size int
}

// NewDoublyList создаёт пустой список
func NewDoublyList() *DoublyList {
	return &DoublyList{}
}

func (list *DoublyList) findNode(value string) *dNode {
	cur := list.head
	for cur != nil && cur.data != value {
		cur = cur.next
	}
	return cur
}

// insertBetween — новый узел между left и right
func (list *DoublyList) insertBetween(left, right *dNode, value string) {
	node := &dNode{data: value, prev: left, next: right}
	if left == nil {
		list.head = node
	} else {
		left.next = node
	}
	if right == nil {
		list.tail = node
	} else {
		right.prev = node
	}
	list.size++
}

// deleteNode удаляет узел
func (list *DoublyList) deleteNode(node *dNode) string {
	if node.prev == nil {
		list.head = node.next
	} else {
		node.prev.next = node.next
	}
	if node.next == nil {
		list.tail = node.prev
	} else {
		node.next.prev = node.prev
	}
	list.size--
	return node.data
}

// PushFront добавляет элемент в начало
func (list *DoublyList) PushFront(value string) {
	list.insertBetween(nil, list.head, value)
}

// PushBack добавляет элемент в конец
func (list *DoublyList) PushBack(value string) {
	list.insertBetween(list.tail, nil, value)
}

// InsertBefore вставляет value перед target
func (list *DoublyList) InsertBefore(target, value string) bool {
	node := list.findNode(target)
	if node == nil {
		return false
	}
	list.insertBetween(node.prev, node, value)
	return true
}

// InsertAfter вставляет value после target
func (list *DoublyList) InsertAfter(target, value string) bool {
	node := list.findNode(target)
	if node == nil {
		return false
	}
	list.insertBetween(node, node.next, value)
	return true
}

// PopFront удаляет первый элемент и возвращает его
func (list *DoublyList) PopFront() (string, error) {
	if list.head == nil {
		return "", ErrEmpty
	}
	return list.deleteNode(list.head), nil
}

// PopBack удаляет последний элемент и возвращает его
func (list *DoublyList) PopBack() (string, error) {
	if list.tail == nil {
		return "", ErrEmpty
	}
	return list.deleteNode(list.tail), nil
}

// RemoveBefore удаляет элемент перед target и возвращает его
func (list *DoublyList) RemoveBefore(target string) (string, error) {
	node := list.findNode(target)
	if node == nil || node.prev == nil {
		return "", ErrNotFound
	}
	return list.deleteNode(node.prev), nil
}

// RemoveAfter удаляет элемент после target и возвращает его
func (list *DoublyList) RemoveAfter(target string) (string, error) {
	node := list.findNode(target)
	if node == nil || node.next == nil {
		return "", ErrNotFound
	}
	return list.deleteNode(node.next), nil
}

// RemoveValue удаляет первое вхождение value
func (list *DoublyList) RemoveValue(value string) bool {
	node := list.findNode(value)
	if node == nil {
		return false
	}
	list.deleteNode(node)
	return true
}

// Clear удаляет все элементы
func (list *DoublyList) Clear() {
	list.head = nil
	list.tail = nil
	list.size = 0
}

// Get возвращает элемент по индексу
func (list *DoublyList) Get(index int) (string, error) {
	if index < 0 || index >= list.size {
		return "", ErrIndex
	}
	cur := list.head
	for i := 0; i < index; i++ {
		cur = cur.next
	}
	return cur.data, nil
}

// Find возвращает индекс первого вхождения или -1
func (list *DoublyList) Find(value string) int {
	index := 0
	for cur := list.head; cur != nil; cur = cur.next {
		if cur.data == value {
			return index
		}
		index++
	}
	return -1
}

// Contains — есть ли значение в списке
func (list *DoublyList) Contains(value string) bool {
	return list.findNode(value) != nil
}

// Size — количество элементов
func (list *DoublyList) Size() int {
	return list.size
}

func (list *DoublyList) items() []string {
	var items []string
	for cur := list.head; cur != nil; cur = cur.next {
		items = append(items, cur.data)
	}
	return items
}

// String — вывод вида [a <-> b <-> c]
func (list *DoublyList) String() string {
	return "[" + strings.Join(list.items(), " <-> ") + "]"
}

// StringReverse — обратный порядок: идём с хвоста по ссылкам prev
func (list *DoublyList) StringReverse() string {
	var items []string
	for cur := list.tail; cur != nil; cur = cur.prev {
		items = append(items, cur.data)
	}
	return "[" + strings.Join(items, " <-> ") + "]"
}

// SaveBinary сохраняет список в бинарный файл
func (list *DoublyList) SaveBinary(filename string) error {
	return saveBinary(filename, list.items())
}

// LoadBinary загружает список из бинарного файла
func (list *DoublyList) LoadBinary(filename string) error {
	items, err := loadBinary(filename)
	if err != nil {
		return err
	}
	list.Clear()
	for _, item := range items {
		list.PushBack(item)
	}
	return nil
}

// SaveText сохраняет список в текстовый файл
func (list *DoublyList) SaveText(filename string) error {
	return saveText(filename, list.items())
}

// LoadText загружает список из текстового файла
func (list *DoublyList) LoadText(filename string) error {
	items, err := loadText(filename)
	if err != nil {
		return err
	}
	list.Clear()
	for _, item := range items {
		list.PushBack(item)
	}
	return nil
}
