// Package structures — структуры данных ЛР1 и ЛР2 в виде типов с методами.
// Поля типов пишутся с маленькой буквы, поэтому снаружи пакета их не видно
// (это аналог private в C++), а методы с большой буквы видны всем (public).
package structures

import (
	"bytes"
	"encoding/binary"
	"errors"
	"os"
	"strconv"
	"strings"
)

// Ошибки, которые возвращают методы структур
var (
	ErrEmpty    = errors.New("структура пуста")
	ErrIndex    = errors.New("индекс вне диапазона")
	ErrNotFound = errors.New("элемент не найден")
	ErrBadFile  = errors.New("файл повреждён")
)

// ---------- Бинарный файл ----------
// Сначала количество строк (int32, 4 байта), потом каждая строка: длина и байты

func saveBinary(filename string, items []string) error {
	var buf bytes.Buffer
	_ = binary.Write(&buf, binary.LittleEndian, int32(len(items)))
	for _, item := range items {
		_ = binary.Write(&buf, binary.LittleEndian, int32(len(item)))
		buf.WriteString(item)
	}
	return os.WriteFile(filename, buf.Bytes(), 0o644)
}

func loadBinary(filename string) ([]string, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, err
	}
	reader := bytes.NewReader(data)
	var count int32
	if binary.Read(reader, binary.LittleEndian, &count) != nil || count < 0 {
		return nil, ErrBadFile
	}
	items := make([]string, 0, count)
	for i := int32(0); i < count; i++ {
		var length int32
		if binary.Read(reader, binary.LittleEndian, &length) != nil || length < 0 || int(length) > reader.Len() {
			return nil, ErrBadFile
		}
		item := make([]byte, length)
		_, _ = reader.Read(item)
		items = append(items, string(item))
	}
	return items, nil
}

// ---------- Текстовый файл ----------
// В первой строке количество, дальше по одному элементу в строке

func saveText(filename string, items []string) error {
	var b strings.Builder
	b.WriteString(strconv.Itoa(len(items)) + "\n")
	for _, item := range items {
		b.WriteString(item + "\n")
	}
	return os.WriteFile(filename, []byte(b.String()), 0o644)
}

func loadText(filename string) ([]string, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, err
	}
	text := strings.ReplaceAll(string(data), "\r\n", "\n") // файл мог быть сохранён в Windows
	lines := strings.Split(text, "\n")
	count, err := strconv.Atoi(lines[0])
	if err != nil || count < 0 || count > len(lines)-1 {
		return nil, ErrBadFile
	}
	return lines[1 : 1+count], nil
}
