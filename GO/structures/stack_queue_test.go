package structures

import (
	"path/filepath"
	"testing"

	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

func TestStack(t *testing.T) {
	stack := NewStack()
	stack.Push("1")
	stack.Push("2")
	stack.Push("3")
	assert.Equal(t, 3, stack.Size())
	assert.Equal(t, "[3 | 2 | 1]", stack.String())
	top, err := stack.Peek()
	require.NoError(t, err)
	assert.Equal(t, "3", top)

	for _, expected := range []string{"3", "2", "1"} { // последним пришёл — первым ушёл
		value, err := stack.Pop()
		require.NoError(t, err)
		assert.Equal(t, expected, value)
	}
	_, err = stack.Pop()
	assert.ErrorIs(t, err, ErrEmpty)
	_, err = stack.Peek()
	assert.ErrorIs(t, err, ErrEmpty)
}

func TestStackFilesKeepTop(t *testing.T) {
	dir := t.TempDir()
	stack := NewStack()
	stack.Push("bottom")
	stack.Push("top")
	require.NoError(t, stack.SaveBinary(filepath.Join(dir, "s.bin")))
	require.NoError(t, stack.SaveText(filepath.Join(dir, "s.txt")))
	stack.Clear()
	assert.Equal(t, 0, stack.Size())

	fromBinary := NewStack()
	require.NoError(t, fromBinary.LoadBinary(filepath.Join(dir, "s.bin")))
	top, _ := fromBinary.Peek()
	assert.Equal(t, "top", top) // вершина осталась вершиной
	fromText := NewStack()
	require.NoError(t, fromText.LoadText(filepath.Join(dir, "s.txt")))
	assert.Equal(t, "[top | bottom]", fromText.String())
	assert.Error(t, fromText.LoadBinary(filepath.Join(dir, "missing")))
	assert.Error(t, fromText.LoadText(filepath.Join(dir, "missing")))
}

func TestQueue(t *testing.T) {
	queue := NewQueue()
	queue.Push("1")
	queue.Push("2")
	queue.Push("3")
	assert.Equal(t, "[1, 2, 3]", queue.String())
	front, err := queue.Front()
	require.NoError(t, err)
	assert.Equal(t, "1", front)

	for _, expected := range []string{"1", "2", "3"} { // первым пришёл — первым ушёл
		value, err := queue.Pop()
		require.NoError(t, err)
		assert.Equal(t, expected, value)
	}
	_, err = queue.Pop()
	assert.ErrorIs(t, err, ErrEmpty)
	_, err = queue.Front()
	assert.ErrorIs(t, err, ErrEmpty)
	queue.Push("again") // после опустошения очередь снова работает
	front, _ = queue.Front()
	assert.Equal(t, "again", front)
}

func TestQueueFiles(t *testing.T) {
	dir := t.TempDir()
	queue := NewQueue()
	queue.Push("a")
	queue.Push("b")
	require.NoError(t, queue.SaveBinary(filepath.Join(dir, "q.bin")))
	require.NoError(t, queue.SaveText(filepath.Join(dir, "q.txt")))
	queue.Clear()
	assert.Equal(t, 0, queue.Size())

	fromBinary := NewQueue()
	require.NoError(t, fromBinary.LoadBinary(filepath.Join(dir, "q.bin")))
	fromText := NewQueue()
	require.NoError(t, fromText.LoadText(filepath.Join(dir, "q.txt")))
	assert.Equal(t, "[a, b]", fromBinary.String())
	assert.Equal(t, "[a, b]", fromText.String())
	assert.Error(t, fromText.LoadBinary(filepath.Join(dir, "missing")))
	assert.Error(t, fromText.LoadText(filepath.Join(dir, "missing")))
}
