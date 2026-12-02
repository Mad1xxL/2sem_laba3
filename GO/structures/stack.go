package structures

import "strings"

// sNode — узел стека и очереди
type sNode struct {
	data string
	next *sNode
}

// Stack — стек (последним пришёл — первым ушёл) на односвязном списке
type Stack struct {
	top  *sNode
	size int
}

// NewStack создаёт пустой стек
func NewStack() *Stack {
	return &Stack{}
}

// Push кладёт элемент на вершину
func (stack *Stack) Push(value string) {
	stack.top = &sNode{data: value, next: stack.top}
	stack.size++
}

// Pop снимает элемент с вершины и возвращает его
func (stack *Stack) Pop() (string, error) {
	if stack.top == nil {
		return "", ErrEmpty
	}
	removed := stack.top.data
	stack.top = stack.top.next
	stack.size--
	return removed, nil
}

// Peek — элемент на вершине без удаления
func (stack *Stack) Peek() (string, error) {
	if stack.top == nil {
		return "", ErrEmpty
	}
	return stack.top.data, nil
}

// Size — количество элементов
func (stack *Stack) Size() int {
	return stack.size
}

// Clear удаляет все элементы
func (stack *Stack) Clear() {
	stack.top = nil
	stack.size = 0
}

// items — значения от вершины ко дну
func (stack *Stack) items() []string {
	var items []string
	for cur := stack.top; cur != nil; cur = cur.next {
		items = append(items, cur.data)
	}
	return items
}

// String — вершина выводится первой: [3 | 2 | 1]
func (stack *Stack) String() string {
	return "[" + strings.Join(stack.items(), " | ") + "]"
}

// SaveBinary сохраняет стек в файл (от вершины ко дну)
func (stack *Stack) SaveBinary(filename string) error {
	return saveBinary(filename, stack.items())
}

// LoadBinary загружает стек из бинарного файла
func (stack *Stack) LoadBinary(filename string) error {
	items, err := loadBinary(filename)
	if err != nil {
		return err
	}
	stack.fill(items)
	return nil
}

// SaveText сохраняет стек в текстовый файл
func (stack *Stack) SaveText(filename string) error {
	return saveText(filename, stack.items())
}

// LoadText загружает стек из текстового файла
func (stack *Stack) LoadText(filename string) error {
	items, err := loadText(filename)
	if err != nil {
		return err
	}
	stack.fill(items)
	return nil
}

// fill — в файле элементы идут от вершины ко дну, поэтому кладём их
// с конца: тогда первый элемент файла снова окажется на вершине
func (stack *Stack) fill(items []string) {
	stack.Clear()
	for i := len(items) - 1; i >= 0; i-- {
		stack.Push(items[i])
	}
}
