package structures

import "strings"

type Array struct {
	data     []string
	size     int      
	capacity int      // сколько помещается в блок
}

func NewArray() *Array {
	return &Array{data: make([]string, 4), capacity: 4}
}

// grow — новый блок в 2 раза больше, старые элементы переносятся в него
func (arr *Array) grow() {
	arr.capacity *= 2
	newData := make([]string, arr.capacity)
	for i := 0; i < arr.size; i++ {
		newData[i] = arr.data[i]
	}
	arr.data = newData
}


func (arr *Array) PushBack(value string) {
	if arr.size == arr.capacity {
		arr.grow()
	}
	arr.data[arr.size] = value
	arr.size++
}


func (arr *Array) Insert(index int, value string) error {
	if index < 0 || index > arr.size {
		return ErrIndex
	}
	if arr.size == arr.capacity {
		arr.grow()
	}
	for i := arr.size; i > index; i-- {
		arr.data[i] = arr.data[i-1]
	}
	arr.data[index] = value
	arr.size++
	return nil
}


func (arr *Array) Get(index int) (string, error) {
	if index < 0 || index >= arr.size {
		return "", ErrIndex
	}
	return arr.data[index], nil
}


func (arr *Array) Set(index int, value string) error {
	if index < 0 || index >= arr.size {
		return ErrIndex
	}
	arr.data[index] = value
	return nil
}


func (arr *Array) Remove(index int) (string, error) {
	if index < 0 || index >= arr.size {
		return "", ErrIndex
	}
	removed := arr.data[index]
	for i := index; i < arr.size-1; i++ {
		arr.data[i] = arr.data[i+1]
	}
	arr.size--
	return removed, nil
}


func (arr *Array) Find(value string) int {
	for i := 0; i < arr.size; i++ {
		if arr.data[i] == value {
			return i
		}
	}
	return -1
}

func (arr *Array) Size() int {
	return arr.size
}

// Clear удаляет все элементы
func (arr *Array) Clear() {
	arr.size = 0
}

// String — вывод вида [a, b, c]
func (arr *Array) String() string {
	return "[" + strings.Join(arr.data[:arr.size], ", ") + "]"
}

// SaveBinary сохраняет массив в бинарный файл
func (arr *Array) SaveBinary(filename string) error {
	return saveBinary(filename, arr.data[:arr.size])
}

// LoadBinary загружает массив из бинарного файла
func (arr *Array) LoadBinary(filename string) error {
	items, err := loadBinary(filename)
	if err != nil {
		return err
	}
	arr.Clear()
	for _, item := range items {
		arr.PushBack(item)
	}
	return nil
}

// SaveText сохраняет массив в текстовый файл
func (arr *Array) SaveText(filename string) error {
	return saveText(filename, arr.data[:arr.size])
}

// LoadText загружает массив из текстового файла
func (arr *Array) LoadText(filename string) error {
	items, err := loadText(filename)
	if err != nil {
		return err
	}
	arr.Clear()
	for _, item := range items {
		arr.PushBack(item)
	}
	return nil
}
