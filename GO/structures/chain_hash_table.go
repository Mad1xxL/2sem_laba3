package structures

// chainNode — пара ключ-значение в цепочке
type chainNode struct {
	key   string
	value string
	next  *chainNode
}

// ChainHashTable — метод цепочек
type ChainHashTable struct {
	buckets  []*chainNode // начала цепочек
	capacity int          // количество корзин
	size     int          // количество пар
}

// NewChainHashTable создаёт таблицу из 8 корзин
func NewChainHashTable() *ChainHashTable {
	return &ChainHashTable{buckets: make([]*chainNode, 8), capacity: 8}
}

// index — номер корзины для ключа
func (table *ChainHashTable) index(key string) int {
	return int(Hash1(key) % uint32(table.capacity))
}

func (table *ChainHashTable) rehash() {
	oldBuckets := table.buckets
	table.capacity *= 2
	table.buckets = make([]*chainNode, table.capacity)
	for _, cur := range oldBuckets {
		for cur != nil {
			next := cur.next
			i := table.index(cur.key)
			cur.next = table.buckets[i] // узел встаёт в начало новой цепочки
			table.buckets[i] = cur
			cur = next
		}
	}
}

func (table *ChainHashTable) Insert(key, value string) {
	i := table.index(key)
	for cur := table.buckets[i]; cur != nil; cur = cur.next {
		if cur.key == key {
			cur.value = value
			return
		}
	}
	table.buckets[i] = &chainNode{key: key, value: value, next: table.buckets[i]}
	table.size++
	if float64(table.size)/float64(table.capacity) > 0.75 {
		table.rehash()
	}
}

// Find ищет ключ в его корзине
func (table *ChainHashTable) Find(key string) (string, bool) {
	for cur := table.buckets[table.index(key)]; cur != nil; cur = cur.next {
		if cur.key == key {
			return cur.value, true
		}
	}
	return "", false
}

// Remove удаляет пару
func (table *ChainHashTable) Remove(key string) bool {
	i := table.index(key)
	var prev *chainNode
	cur := table.buckets[i]
	for cur != nil && cur.key != key {
		prev = cur
		cur = cur.next
	}
	if cur == nil {
		return false
	}
	if prev == nil {
		table.buckets[i] = cur.next // удаляем первый узел цепочки
	} else {
		prev.next = cur.next
	}
	table.size--
	return true
}

// Contains — есть ли ключ
func (table *ChainHashTable) Contains(key string) bool {
	_, found := table.Find(key)
	return found
}

// Size — количество пар
func (table *ChainHashTable) Size() int { return table.size }

// Capacity — количество корзин
func (table *ChainHashTable) Capacity() int { return table.capacity }

// Clear удаляет все пары
func (table *ChainHashTable) Clear() {
	for i := range table.buckets {
		table.buckets[i] = nil
	}
	table.size = 0
}

// All возвращает все пары
func (table *ChainHashTable) All() (keys, values []string) {
	for _, cur := range table.buckets {
		for ; cur != nil; cur = cur.next {
			keys = append(keys, cur.key)
			values = append(values, cur.value)
		}
	}
	return keys, values
}

// String — вывод вида {key: value, ...}
func (table *ChainHashTable) String() string { return tableString(table) }

// SaveBinary сохраняет пары в бинарный файл
func (table *ChainHashTable) SaveBinary(filename string) error {
	return saveBinary(filename, tableItems(table))
}

// LoadBinary загружает пары из бинарного файла
func (table *ChainHashTable) LoadBinary(filename string) error {
	items, err := loadBinary(filename)
	return tableFill(table, items, err)
}

// SaveText сохраняет пары в текстовый файл
func (table *ChainHashTable) SaveText(filename string) error {
	return saveText(filename, tableItems(table))
}

// LoadText загружает пары из текстового файла
func (table *ChainHashTable) LoadText(filename string) error {
	items, err := loadText(filename)
	return tableFill(table, items, err)
}
