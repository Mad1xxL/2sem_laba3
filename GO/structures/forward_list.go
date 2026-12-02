package structures

import "strings"

// fNode — узел односвязного списка
type fNode struct {
	data string
	next *fNode
}

// ForwardList — односвязный список: каждый узел знает только следующий
type ForwardList struct {
	head *fNode
	tail *fNode
	size int
}

// NewForwardList создаёт пустой список
func NewForwardList() *ForwardList {
	return &ForwardList{}
}

// findNode — узел с нужным значением или nil
func (list *ForwardList) findNode(value string) *fNode {
	cur := list.head
	for cur != nil && cur.data != value {
		cur = cur.next
	}
	return cur
}

// findPrev — предыдущий узел. Ссылок назад нет, поэтому идём с головы — O(n)
func (list *ForwardList) findPrev(node *fNode) *fNode {
	if node == list.head {
		return nil
	}
	cur := list.head
	for cur.next != node {
		cur = cur.next
	}
	return cur
}

// deleteNode удаляет узел из списка и возвращает его значение
func (list *ForwardList) deleteNode(node *fNode) string {
	prev := list.findPrev(node)
	if prev == nil {
		list.head = node.next
	} else {
		prev.next = node.next
	}
	if node == list.tail {
		list.tail = prev
	}
	list.size--
	return node.data
}

// PushFront добавляет элемент в начало
func (list *ForwardList) PushFront(value string) {
	list.head = &fNode{data: value, next: list.head}
	if list.tail == nil {
		list.tail = list.head
	}
	list.size++
}

// PushBack добавляет элемент в конец
func (list *ForwardList) PushBack(value string) {
	node := &fNode{data: value}
	if list.tail == nil {
		list.head = node
	} else {
		list.tail.next = node
	}
	list.tail = node
	list.size++
}

// InsertBefore вставляет value перед target. false — если target нет
func (list *ForwardList) InsertBefore(target, value string) bool {
	node := list.findNode(target)
	if node == nil {
		return false
	}
	prev := list.findPrev(node)
	if prev == nil {
		list.PushFront(value)
	} else {
		prev.next = &fNode{data: value, next: node}
		list.size++
	}
	return true
}

// InsertAfter вставляет value после target. false — если target нет
func (list *ForwardList) InsertAfter(target, value string) bool {
	node := list.findNode(target)
	if node == nil {
		return false
	}
	if node == list.tail {
		list.PushBack(value)
	} else {
		node.next = &fNode{data: value, next: node.next}
		list.size++
	}
	return true
}

// PopFront удаляет первый элемент и возвращает его
func (list *ForwardList) PopFront() (string, error) {
	if list.head == nil {
		return "", ErrEmpty
	}
	return list.deleteNode(list.head), nil
}

// PopBack удаляет последний элемент и возвращает его
func (list *ForwardList) PopBack() (string, error) {
	if list.tail == nil {
		return "", ErrEmpty
	}
	return list.deleteNode(list.tail), nil
}

// RemoveBefore удаляет элемент перед target и возвращает его
func (list *ForwardList) RemoveBefore(target string) (string, error) {
	node := list.findNode(target)
	if node == nil || node == list.head {
		return "", ErrNotFound
	}
	return list.deleteNode(list.findPrev(node)), nil
}

// RemoveAfter удаляет элемент после target и возвращает его
func (list *ForwardList) RemoveAfter(target string) (string, error) {
	node := list.findNode(target)
	if node == nil || node.next == nil {
		return "", ErrNotFound
	}
	return list.deleteNode(node.next), nil
}

// RemoveValue удаляет первое вхождение value
func (list *ForwardList) RemoveValue(value string) bool {
	node := list.findNode(value)
	if node == nil {
		return false
	}
	list.deleteNode(node)
	return true
}

// Clear удаляет все элементы (память освободит сборщик мусора)
func (list *ForwardList) Clear() {
	list.head = nil
	list.tail = nil
	list.size = 0
}

// Get возвращает элемент по индексу
func (list *ForwardList) Get(index int) (string, error) {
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
func (list *ForwardList) Find(value string) int {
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
func (list *ForwardList) Contains(value string) bool {
	return list.findNode(value) != nil
}

// Size — количество элементов
func (list *ForwardList) Size() int {
	return list.size
}

// items — все значения по порядку
func (list *ForwardList) items() []string {
	var items []string
	for cur := list.head; cur != nil; cur = cur.next {
		items = append(items, cur.data)
	}
	return items
}

// String — вывод вида [a -> b -> c]
func (list *ForwardList) String() string {
	return "[" + strings.Join(list.items(), " -> ") + "]"
}

// SaveBinary сохраняет список в бинарный файл
func (list *ForwardList) SaveBinary(filename string) error {
	return saveBinary(filename, list.items())
}

// LoadBinary загружает список из бинарного файла
func (list *ForwardList) LoadBinary(filename string) error {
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
func (list *ForwardList) SaveText(filename string) error {
	return saveText(filename, list.items())
}

// LoadText загружает список из текстового файла
func (list *ForwardList) LoadText(filename string) error {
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
