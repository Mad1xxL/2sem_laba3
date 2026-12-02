package structures

import (
	"os"
	"path/filepath"
	"strconv"
	"testing"

	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

// Обе таблицы проверяются одними и теми же тестами через интерфейс HashTable
var tables = []struct {
	name   string
	create func() HashTable
}{
	{"ChainHashTable", func() HashTable { return NewChainHashTable() }},
	{"CuckooHashTable", func() HashTable { return NewCuckooHashTable() }},
}

func TestHashTableInsertFind(t *testing.T) {
	for _, tt := range tables {
		t.Run(tt.name, func(t *testing.T) {
			table := tt.create()
			table.Insert("one", "1")
			table.Insert("two", "2")
			assert.Equal(t, 2, table.Size())
			value, found := table.Find("one")
			assert.True(t, found)
			assert.Equal(t, "1", value)
			_, found = table.Find("three")
			assert.False(t, found)

			table.Insert("one", "100") // такой ключ уже есть — меняется значение
			assert.Equal(t, 2, table.Size())
			value, _ = table.Find("one")
			assert.Equal(t, "100", value)
			assert.True(t, table.Contains("two"))
			assert.False(t, table.Contains("three"))
		})
	}
}

func TestHashTableRemove(t *testing.T) {
	for _, tt := range tables {
		t.Run(tt.name, func(t *testing.T) {
			table := tt.create()
			table.Insert("a", "1")
			table.Insert("b", "2")
			assert.True(t, table.Remove("a"))
			assert.False(t, table.Remove("a"))
			assert.False(t, table.Contains("a"))
			assert.True(t, table.Remove("b"))
			assert.Equal(t, 0, table.Size())
		})
	}
}

// Много ключей: таблица несколько раз увеличится и ничего не потеряет
func TestHashTableManyKeys(t *testing.T) {
	for _, tt := range tables {
		t.Run(tt.name, func(t *testing.T) {
			table := tt.create()
			for i := 0; i < 1000; i++ {
				table.Insert("key"+strconv.Itoa(i), strconv.Itoa(i))
			}
			assert.Equal(t, 1000, table.Size())
			for i := 0; i < 1000; i++ {
				value, found := table.Find("key" + strconv.Itoa(i))
				require.True(t, found)
				require.Equal(t, strconv.Itoa(i), value)
			}
			for i := 0; i < 1000; i += 2 {
				assert.True(t, table.Remove("key"+strconv.Itoa(i)))
			}
			assert.Equal(t, 500, table.Size())
			table.Clear()
			assert.Equal(t, 0, table.Size())
			assert.False(t, table.Contains("key1"))
		})
	}
}

func TestHashTableCapacityGrows(t *testing.T) {
	chain := NewChainHashTable()
	cuckoo := NewCuckooHashTable()
	for i := 0; i < 100; i++ {
		chain.Insert(strconv.Itoa(i), "v")
		cuckoo.Insert(strconv.Itoa(i), "v")
	}
	assert.Greater(t, chain.Capacity(), 8)
	assert.Greater(t, cuckoo.Capacity(), 8)
}

// Ключи, вытолкнутые во вторую таблицу, тоже находятся, меняются и удаляются
func TestCuckooSecondTable(t *testing.T) {
	table := NewCuckooHashTable()
	for i := 0; i < 200; i++ {
		table.Insert(strconv.Itoa(i), "old")
	}
	for i := 0; i < 200; i++ {
		table.Insert(strconv.Itoa(i), "new")
	}
	assert.Equal(t, 200, table.Size())
	for i := 0; i < 200; i++ {
		value, found := table.Find(strconv.Itoa(i))
		require.True(t, found)
		require.Equal(t, "new", value)
		require.True(t, table.Remove(strconv.Itoa(i)))
	}
}

func TestChainRemoveFromMiddle(t *testing.T) {
	table := NewChainHashTable()
	// ключи с одинаковым остатком от деления хеша на 8 попадают в одну корзину
	var keys []string
	for i := 0; len(keys) < 3; i++ {
		if Hash1(strconv.Itoa(i))%8 == 0 {
			keys = append(keys, strconv.Itoa(i))
		}
	}
	for _, key := range keys {
		table.Insert(key, "v") // цепочка: keys[2] -> keys[1] -> keys[0]
	}
	assert.True(t, table.Remove(keys[1])) // из середины
	assert.True(t, table.Remove(keys[0])) // из конца
	assert.True(t, table.Remove(keys[2])) // из начала
}

func TestHashTableString(t *testing.T) {
	chain := NewChainHashTable()
	cuckoo := NewCuckooHashTable()
	assert.Equal(t, "{}", chain.String())
	chain.Insert("k", "v")
	cuckoo.Insert("k", "v")
	assert.Equal(t, "{k: v}", chain.String())
	assert.Equal(t, "{k: v}", cuckoo.String())
}

func TestHashFunctions(t *testing.T) {
	assert.Equal(t, uint32(97*31+98), Hash1("ab")) // 'a' = 97, 'b' = 98
	assert.Equal(t, uint32(2166136261), Hash2(""))
	assert.NotEqual(t, Hash1("abc"), Hash2("abc"))
}

func TestHashTableFiles(t *testing.T) {
	dir := t.TempDir()
	chain := NewChainHashTable()
	chain.Insert("apple", "1")
	chain.Insert("banana", "2")
	cuckoo := NewCuckooHashTable()
	cuckoo.Insert("apple", "1")
	cuckoo.Insert("banana", "2")

	require.NoError(t, chain.SaveBinary(filepath.Join(dir, "c.bin")))
	require.NoError(t, chain.SaveText(filepath.Join(dir, "c.txt")))
	require.NoError(t, cuckoo.SaveBinary(filepath.Join(dir, "k.bin")))
	require.NoError(t, cuckoo.SaveText(filepath.Join(dir, "k.txt")))

	loadedChain := NewChainHashTable()
	require.NoError(t, loadedChain.LoadBinary(filepath.Join(dir, "c.bin")))
	assert.Equal(t, 2, loadedChain.Size())
	require.NoError(t, loadedChain.LoadText(filepath.Join(dir, "c.txt")))
	value, _ := loadedChain.Find("banana")
	assert.Equal(t, "2", value)

	loadedCuckoo := NewCuckooHashTable()
	require.NoError(t, loadedCuckoo.LoadBinary(filepath.Join(dir, "k.bin")))
	require.NoError(t, loadedCuckoo.LoadText(filepath.Join(dir, "k.txt")))
	value, _ = loadedCuckoo.Find("apple")
	assert.Equal(t, "1", value)

	// нечётное количество строк — у последнего ключа нет значения
	odd := filepath.Join(dir, "odd.txt")
	require.NoError(t, os.WriteFile(odd, []byte("1\nkey\n"), 0o644))
	assert.ErrorIs(t, loadedChain.LoadText(odd), ErrBadFile)
	assert.Error(t, loadedCuckoo.LoadBinary(filepath.Join(dir, "missing")))
}
