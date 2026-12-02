package structures

import (
	"os"
	"path/filepath"
	"strconv"
	"testing"

	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

func TestArrayPushAndGet(t *testing.T) {
	arr := NewArray()
	assert.Equal(t, "[]", arr.String())
	for i := 0; i < 10; i++ { // больше начальной ёмкости 4 — массив расширится
		arr.PushBack(strconv.Itoa(i))
	}
	assert.Equal(t, 10, arr.Size())
	value, err := arr.Get(9)
	require.NoError(t, err)
	assert.Equal(t, "9", value)
}

func TestArrayInsert(t *testing.T) {
	arr := NewArray()
	arr.PushBack("b")
	require.NoError(t, arr.Insert(0, "a")) // в начало
	require.NoError(t, arr.Insert(2, "d")) // в конец
	require.NoError(t, arr.Insert(2, "c")) // в середину
	assert.Equal(t, "[a, b, c, d]", arr.String())
	for i := 0; i < 10; i++ {
		require.NoError(t, arr.Insert(0, "x")) // вставка с расширением
	}
	assert.Equal(t, 14, arr.Size())
	assert.ErrorIs(t, arr.Insert(-1, "x"), ErrIndex)
	assert.ErrorIs(t, arr.Insert(100, "x"), ErrIndex)
}

func TestArraySetFindRemove(t *testing.T) {
	arr := NewArray()
	arr.PushBack("a")
	arr.PushBack("b")
	arr.PushBack("c")
	require.NoError(t, arr.Set(1, "B"))
	assert.Equal(t, 1, arr.Find("B"))
	assert.Equal(t, -1, arr.Find("zzz"))
	removed, err := arr.Remove(0) // Remove возвращает удалённый элемент
	require.NoError(t, err)
	assert.Equal(t, "a", removed)
	assert.Equal(t, "[B, c]", arr.String())
}

func TestArrayWrongIndex(t *testing.T) {
	arr := NewArray()
	_, err := arr.Get(0)
	assert.ErrorIs(t, err, ErrIndex)
	assert.ErrorIs(t, arr.Set(5, "x"), ErrIndex)
	_, err = arr.Remove(-1)
	assert.ErrorIs(t, err, ErrIndex)
}

func TestArrayClear(t *testing.T) {
	arr := NewArray()
	arr.PushBack("a")
	arr.Clear()
	assert.Equal(t, 0, arr.Size())
}

func TestArrayFiles(t *testing.T) {
	dir := t.TempDir() // временная папка, удалится после теста
	arr := NewArray()
	arr.PushBack("hello")
	arr.PushBack("")
	arr.PushBack("строка с пробелами")
	require.NoError(t, arr.SaveBinary(filepath.Join(dir, "a.bin")))
	require.NoError(t, arr.SaveText(filepath.Join(dir, "a.txt")))

	fromBinary := NewArray()
	fromBinary.PushBack("old") // старое содержимое должно замениться
	require.NoError(t, fromBinary.LoadBinary(filepath.Join(dir, "a.bin")))
	assert.Equal(t, arr.String(), fromBinary.String())

	fromText := NewArray()
	require.NoError(t, fromText.LoadText(filepath.Join(dir, "a.txt")))
	assert.Equal(t, arr.String(), fromText.String())

	content, err := os.ReadFile(filepath.Join(dir, "a.txt"))
	require.NoError(t, err)
	assert.Equal(t, "3\nhello\n\nстрока с пробелами\n", string(content))
}

func TestBadFiles(t *testing.T) {
	dir := t.TempDir()
	arr := NewArray()
	assert.Error(t, arr.LoadBinary(filepath.Join(dir, "missing.bin")))
	assert.Error(t, arr.LoadText(filepath.Join(dir, "missing.txt")))

	bad := filepath.Join(dir, "bad")
	cases := []string{
		"ab",                                 // меньше 4 байт — количество не прочитать
		"\x01\x00\x00\x00\x05\x00\x00\x00he", // обещано 5 символов, а есть 2
		"\x01\x00\x00\x00",                   // нет длины строки
		"\xff\xff\xff\xff",                   // отрицательное количество
	}
	for _, content := range cases {
		require.NoError(t, os.WriteFile(bad, []byte(content), 0o644))
		assert.ErrorIs(t, arr.LoadBinary(bad), ErrBadFile, content)
	}

	for _, content := range []string{"abc\n", "3\nx\n", "-1\n"} {
		require.NoError(t, os.WriteFile(bad, []byte(content), 0o644))
		assert.ErrorIs(t, arr.LoadText(bad), ErrBadFile, content)
	}

	require.NoError(t, os.WriteFile(bad, []byte("2\r\na\r\nb\r\n"), 0o644)) // файл из Windows
	require.NoError(t, arr.LoadText(bad))
	assert.Equal(t, "[a, b]", arr.String())
}
