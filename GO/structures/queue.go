package structures

import "strings"

// Queue — очередь (первым пришёл — первым ушёл): добавляем в хвост, забираем из головы
type Queue struct {
	head *sNode
	tail *sNode
	size int
}

// NewQueue создаёт пустую очередь
func NewQueue() *Queue {
	return &Queue{}
}

// Push добавляет элемент в хвост
func (queue *Queue) Push(value string) {
	node := &sNode{data: value}
	if queue.tail == nil {
		queue.head = node
	} else {
		queue.tail.next = node
	}
	queue.tail = node
	queue.size++
}

// Pop забирает элемент из головы и возвращает его
func (queue *Queue) Pop() (string, error) {
	if queue.head == nil {
		return "", ErrEmpty
	}
	removed := queue.head.data
	queue.head = queue.head.next
	if queue.head == nil {
		queue.tail = nil // очередь опустела
	}
	queue.size--
	return removed, nil
}

// Front — элемент в голове без удаления
func (queue *Queue) Front() (string, error) {
	if queue.head == nil {
		return "", ErrEmpty
	}
	return queue.head.data, nil
}

// Size — количество элементов
func (queue *Queue) Size() int {
	return queue.size
}

// Clear удаляет все элементы
func (queue *Queue) Clear() {
	queue.head = nil
	queue.tail = nil
	queue.size = 0
}

func (queue *Queue) items() []string {
	var items []string
	for cur := queue.head; cur != nil; cur = cur.next {
		items = append(items, cur.data)
	}
	return items
}

// String — голова выводится первой: [1, 2, 3]
func (queue *Queue) String() string {
	return "[" + strings.Join(queue.items(), ", ") + "]"
}

// SaveBinary сохраняет очередь в бинарный файл
func (queue *Queue) SaveBinary(filename string) error {
	return saveBinary(filename, queue.items())
}

// LoadBinary загружает очередь из бинарного файла
func (queue *Queue) LoadBinary(filename string) error {
	items, err := loadBinary(filename)
	if err != nil {
		return err
	}
	queue.Clear()
	for _, item := range items {
		queue.Push(item)
	}
	return nil
}

// SaveText сохраняет очередь в текстовый файл
func (queue *Queue) SaveText(filename string) error {
	return saveText(filename, queue.items())
}

// LoadText загружает очередь из текстового файла
func (queue *Queue) LoadText(filename string) error {
	items, err := loadText(filename)
	if err != nil {
		return err
	}
	queue.Clear()
	for _, item := range items {
		queue.Push(item)
	}
	return nil
}
