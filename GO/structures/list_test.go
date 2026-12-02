package structures

import (
	"path/filepath"
	"testing"

	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

// ---------- ForwardList ----------

func TestForwardListPushPop(t *testing.T) {
	list := NewForwardList()
	list.PushBack("b")
	list.PushFront("a")
	list.PushBack("c")
	assert.Equal(t, "[a -> b -> c]", list.String())

	value, err := list.PopFront() // Pop возвращает удалённое значение
	require.NoError(t, err)
	assert.Equal(t, "a", value)
	value, _ = list.PopBack()
	assert.Equal(t, "c", value)
	value, _ = list.PopBack()
	assert.Equal(t, "b", value)

	_, err = list.PopFront()
	assert.ErrorIs(t, err, ErrEmpty)
	_, err = list.PopBack()
	assert.ErrorIs(t, err, ErrEmpty)
	list.PushFront("x") // в пустой список
	assert.Equal(t, "[x]", list.String())
}

func TestForwardListInsert(t *testing.T) {
	list := NewForwardList()
	list.PushBack("b")
	list.PushBack("d")
	assert.True(t, list.InsertBefore("b", "a")) // перед головой
	assert.True(t, list.InsertBefore("d", "c"))
	assert.True(t, list.InsertAfter("d", "e")) // после хвоста
	assert.True(t, list.InsertAfter("a", "a2"))
	assert.False(t, list.InsertBefore("zzz", "x"))
	assert.False(t, list.InsertAfter("zzz", "x"))
	assert.Equal(t, "[a -> a2 -> b -> c -> d -> e]", list.String())
}

func TestForwardListRemove(t *testing.T) {
	list := NewForwardList()
	for _, value := range []string{"a", "b", "c", "d"} {
		list.PushBack(value)
	}
	value, err := list.RemoveBefore("c")
	require.NoError(t, err)
	assert.Equal(t, "b", value)
	value, _ = list.RemoveAfter("c") // удалили хвост
	assert.Equal(t, "d", value)
	value, _ = list.RemoveBefore("c") // удалили голову
	assert.Equal(t, "a", value)
	_, err = list.RemoveBefore("c")
	assert.ErrorIs(t, err, ErrNotFound)
	_, err = list.RemoveAfter("c")
	assert.ErrorIs(t, err, ErrNotFound)
	list.PushBack("e")
	assert.True(t, list.RemoveValue("e"))
	assert.False(t, list.RemoveValue("zzz"))
	assert.Equal(t, "[c]", list.String())
	list.Clear()
	assert.Equal(t, 0, list.Size())
}

func TestForwardListSearch(t *testing.T) {
	list := NewForwardList()
	list.PushBack("a")
	list.PushBack("b")
	value, err := list.Get(1)
	require.NoError(t, err)
	assert.Equal(t, "b", value)
	_, err = list.Get(2)
	assert.ErrorIs(t, err, ErrIndex)
	assert.Equal(t, 1, list.Find("b"))
	assert.Equal(t, -1, list.Find("zzz"))
	assert.True(t, list.Contains("a"))
	assert.False(t, list.Contains("zzz"))
}

func TestForwardListFiles(t *testing.T) {
	dir := t.TempDir()
	list := NewForwardList()
	list.PushBack("a")
	list.PushBack("b")
	require.NoError(t, list.SaveBinary(filepath.Join(dir, "l.bin")))
	require.NoError(t, list.SaveText(filepath.Join(dir, "l.txt")))

	fromBinary := NewForwardList()
	require.NoError(t, fromBinary.LoadBinary(filepath.Join(dir, "l.bin")))
	fromText := NewForwardList()
	require.NoError(t, fromText.LoadText(filepath.Join(dir, "l.txt")))
	assert.Equal(t, "[a -> b]", fromBinary.String())
	assert.Equal(t, "[a -> b]", fromText.String())
	assert.Error(t, fromText.LoadBinary(filepath.Join(dir, "missing")))
	assert.Error(t, fromText.LoadText(filepath.Join(dir, "missing")))
}

// ---------- DoublyList ----------

func TestDoublyListPushPop(t *testing.T) {
	list := NewDoublyList()
	list.PushBack("b")
	list.PushFront("a")
	list.PushBack("c")
	assert.Equal(t, "[a <-> b <-> c]", list.String())
	assert.Equal(t, "[c <-> b <-> a]", list.StringReverse())

	value, _ := list.PopFront()
	assert.Equal(t, "a", value)
	value, _ = list.PopBack()
	assert.Equal(t, "c", value)
	value, _ = list.PopBack()
	assert.Equal(t, "b", value)
	_, err := list.PopFront()
	assert.ErrorIs(t, err, ErrEmpty)
	_, err = list.PopBack()
	assert.ErrorIs(t, err, ErrEmpty)
}

func TestDoublyListInsert(t *testing.T) {
	list := NewDoublyList()
	list.PushBack("b")
	list.PushBack("d")
	assert.True(t, list.InsertBefore("b", "a"))
	assert.True(t, list.InsertBefore("d", "c"))
	assert.True(t, list.InsertAfter("d", "e"))
	assert.False(t, list.InsertBefore("zzz", "x"))
	assert.False(t, list.InsertAfter("zzz", "x"))
	assert.Equal(t, "[a <-> b <-> c <-> d <-> e]", list.String())
	assert.Equal(t, "[e <-> d <-> c <-> b <-> a]", list.StringReverse())
}

func TestDoublyListRemove(t *testing.T) {
	list := NewDoublyList()
	for _, value := range []string{"a", "b", "c", "d"} {
		list.PushBack(value)
	}
	value, _ := list.RemoveBefore("c")
	assert.Equal(t, "b", value)
	value, _ = list.RemoveAfter("c")
	assert.Equal(t, "d", value)
	value, _ = list.RemoveBefore("c")
	assert.Equal(t, "a", value)
	_, err := list.RemoveBefore("c")
	assert.ErrorIs(t, err, ErrNotFound)
	_, err = list.RemoveAfter("c")
	assert.ErrorIs(t, err, ErrNotFound)
	assert.True(t, list.RemoveValue("c"))
	assert.False(t, list.RemoveValue("c"))
	assert.Equal(t, "[]", list.String())
}

func TestDoublyListSearchAndFiles(t *testing.T) {
	list := NewDoublyList()
	list.PushBack("a")
	list.PushBack("b")
	value, _ := list.Get(1)
	assert.Equal(t, "b", value)
	_, err := list.Get(-1)
	assert.ErrorIs(t, err, ErrIndex)
	assert.Equal(t, 1, list.Find("b"))
	assert.Equal(t, -1, list.Find("zzz"))
	assert.True(t, list.Contains("a"))

	dir := t.TempDir()
	require.NoError(t, list.SaveBinary(filepath.Join(dir, "d.bin")))
	require.NoError(t, list.SaveText(filepath.Join(dir, "d.txt")))
	fromBinary := NewDoublyList()
	require.NoError(t, fromBinary.LoadBinary(filepath.Join(dir, "d.bin")))
	fromText := NewDoublyList()
	require.NoError(t, fromText.LoadText(filepath.Join(dir, "d.txt")))
	assert.Equal(t, "[a <-> b]", fromBinary.String())
	assert.Equal(t, "[b <-> a]", fromText.StringReverse()) // ссылки prev тоже восстановились
	assert.Error(t, fromText.LoadBinary(filepath.Join(dir, "missing")))
	assert.Error(t, fromText.LoadText(filepath.Join(dir, "missing")))
	list.Clear()
	assert.Equal(t, 0, list.Size())
}
