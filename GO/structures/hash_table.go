package structures

import "strings"

// Hash1 — полиномиальная хеш-функция: h = h * 31 + символ
func Hash1(key string) uint32 {
	var hash uint32
	for i := 0; i < len(key); i++ {
		hash = hash*31 + uint32(key[i])
	}
	return hash
}

// Hash2 — хеш-функция FNV-1a: h = (h ^ символ) * 16777619
func Hash2(key string) uint32 {
	hash := uint32(2166136261)
	for i := 0; i < len(key); i++ {
		hash ^= uint32(key[i])
		hash *= 16777619
	}
	return hash
}

// HashTable — интерфейс хеш-таблицы «ключ -> значение».
// В Go нет наследования: тип подходит под интерфейс,
// если у него есть все перечисленные методы
type HashTable interface {
	Insert(key, value string)
	Find(key string) (string, bool)
	Contains(key string) bool
	Remove(key string) bool
	Size() int
	Clear()
	All() (keys, values []string) // все пары
}

// Общий код для любой хеш-таблицы. Функции принимают интерфейс HashTable,
// поэтому работают и с ChainHashTable, и с CuckooHashTable

func tableString(table HashTable) string {
	keys, values := table.All()
	pairs := make([]string, len(keys))
	for i := range keys {
		pairs[i] = keys[i] + ": " + values[i]
	}
	return "{" + strings.Join(pairs, ", ") + "}"
}

// tableItems — пары в одну строку: ключ1, значение1, ключ2, значение2...
func tableItems(table HashTable) []string {
	keys, values := table.All()
	items := make([]string, 0, 2*len(keys))
	for i := range keys {
		items = append(items, keys[i], values[i])
	}
	return items
}

// tableFill заполняет таблицу парами из файла
func tableFill(table HashTable, items []string, err error) error {
	if err != nil {
		return err
	}
	if len(items)%2 != 0 {
		return ErrBadFile
	}
	table.Clear()
	for i := 0; i < len(items); i += 2 {
		table.Insert(items[i], items[i+1])
	}
	return nil
}
