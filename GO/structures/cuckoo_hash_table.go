package structures

const maxKicks = 32 // после стольких выталкиваний подряд считаем, что зациклились

// cell — ячейка таблицы кукушки
type cell struct {
	key   string
	value string
	used  bool // занята ли ячейка
}

// CuckooHashTable — хеширование кукушки: две таблицы и две хеш-функции.
type CuckooHashTable struct {
	table1   []cell
	table2   []cell
	capacity int // размер каждой таблицы
	size     int // количество пар
}

// NewCuckooHashTable создаёт две таблицы по 8 ячеек
func NewCuckooHashTable() *CuckooHashTable {
	return &CuckooHashTable{table1: make([]cell, 8), table2: make([]cell, 8), capacity: 8}
}

func (table *CuckooHashTable) index1(key string) int {
	return int(Hash1(key) % uint32(table.capacity))
}

func (table *CuckooHashTable) index2(key string) int {
	return int(Hash2(key) % uint32(table.capacity))
}

// rehash
func (table *CuckooHashTable) rehash(newCapacity int) {
	old1, old2 := table.table1, table.table2
	table.capacity = newCapacity
	table.table1 = make([]cell, newCapacity)
	table.table2 = make([]cell, newCapacity)
	table.size = 0
	for i := range old1 {
		if old1[i].used {
			table.Insert(old1[i].key, old1[i].value)
		}
		if old2[i].used {
			table.Insert(old2[i].key, old2[i].value)
		}
	}
}


func (table *CuckooHashTable) Insert(key, value string) {
	// 1. Ключ уже есть — меняем значение
	if c := &table.table1[table.index1(key)]; c.used && c.key == key {
		c.value = value
		return
	}
	if c := &table.table2[table.index2(key)]; c.used && c.key == key {
		c.value = value
		return
	}

	// 2. Занято больше 40% всех ячеек — увеличиваем таблицы заранее
	load := float64(table.size+1) / float64(2*table.capacity)
	if load > 0.4 {
		table.rehash(table.capacity * 2)
	}

	// 3. Вставка с выталкиванием
	for kick := 0; kick < maxKicks; kick++ {
		place1 := &table.table1[table.index1(key)]
		if !place1.used {
			*place1 = cell{key: key, value: value, used: true}
			table.size++
			return
		}
		// место занято: забираем его, а старый ключ пойдёт во вторую таблицу
		key, place1.key = place1.key, key
		value, place1.value = place1.value, value

		place2 := &table.table2[table.index2(key)]
		if !place2.used {
			*place2 = cell{key: key, value: value, used: true}
			table.size++
			return
		}
		// во второй таблице тоже занято: выталкиваем оттуда обратно в первую
		key, place2.key = place2.key, key
		value, place2.value = place2.value, value
	}

	// 4. Зациклились: увеличиваем таблицы и вставляем ключ, оставшийся без места
	table.rehash(table.capacity * 2)
	table.Insert(key, value)
}

// Find проверяет две ячейки — больше ключу лежать негде
func (table *CuckooHashTable) Find(key string) (string, bool) {
	if c := table.table1[table.index1(key)]; c.used && c.key == key {
		return c.value, true
	}
	if c := table.table2[table.index2(key)]; c.used && c.key == key {
		return c.value, true
	}
	return "", false
}


func (table *CuckooHashTable) Remove(key string) bool {
	if c := &table.table1[table.index1(key)]; c.used && c.key == key {
		*c = cell{}
		table.size--
		return true
	}
	if c := &table.table2[table.index2(key)]; c.used && c.key == key {
		*c = cell{}
		table.size--
		return true
	}
	return false
}

// Contains — есть ли ключ
func (table *CuckooHashTable) Contains(key string) bool {
	_, found := table.Find(key)
	return found
}

// Size — количество пар
func (table *CuckooHashTable) Size() int { return table.size }

// Capacity — размер каждой из двух таблиц
func (table *CuckooHashTable) Capacity() int { return table.capacity }

// Clear удаляет все пары
func (table *CuckooHashTable) Clear() {
	for i := range table.table1 {
		table.table1[i] = cell{}
		table.table2[i] = cell{}
	}
	table.size = 0
}

// All возвращает все пары: сначала из первой таблицы, потом из второй
func (table *CuckooHashTable) All() (keys, values []string) {
	for _, c := range table.table1 {
		if c.used {
			keys = append(keys, c.key)
			values = append(values, c.value)
		}
	}
	for _, c := range table.table2 {
		if c.used {
			keys = append(keys, c.key)
			values = append(values, c.value)
		}
	}
	return keys, values
}

// String — вывод вида {key: value, ...}
func (table *CuckooHashTable) String() string { return tableString(table) }

// SaveBinary сохраняет пары в бинарный файл
func (table *CuckooHashTable) SaveBinary(filename string) error {
	return saveBinary(filename, tableItems(table))
}

// LoadBinary загружает пары из бинарного файла
func (table *CuckooHashTable) LoadBinary(filename string) error {
	items, err := loadBinary(filename)
	return tableFill(table, items, err)
}

// SaveText сохраняет пары в текстовый файл
func (table *CuckooHashTable) SaveText(filename string) error {
	return saveText(filename, tableItems(table))
}

// LoadText загружает пары из текстового файла
func (table *CuckooHashTable) LoadText(filename string) error {
	items, err := loadText(filename)
	return tableFill(table, items, err)
}
