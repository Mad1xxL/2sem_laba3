package structures

import (
	"os"
	"path/filepath"
	"testing"

	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

func makeTree(count int) *CompleteBinaryTree {
	tree := NewCompleteBinaryTree()
	for value := 1; value <= count; value++ {
		tree.Insert(value)
	}
	return tree
}

func TestTreeEmpty(t *testing.T) {
	tree := NewCompleteBinaryTree()
	assert.Equal(t, 0, tree.Size())
	assert.Equal(t, 0, tree.Height())
	assert.Equal(t, "", tree.LevelOrder())
	assert.Equal(t, "(пусто)", tree.Draw())
	assert.False(t, tree.Contains(1))
	assert.False(t, tree.Remove(1))
}

func TestTreeTraversals(t *testing.T) {
	tree := makeTree(7)
	assert.Equal(t, 7, tree.Size())
	assert.Equal(t, 3, tree.Height())
	assert.Equal(t, "1 2 3 4 5 6 7", tree.LevelOrder())
	assert.Equal(t, "4 2 5 1 6 3 7", tree.InOrder())
	assert.Equal(t, "1 2 4 5 3 6 7", tree.PreOrder())
	assert.Equal(t, "4 5 2 6 7 3 1", tree.PostOrder())
	assert.True(t, tree.Contains(5))
	assert.False(t, tree.Contains(8))
}

func TestTreeDraw(t *testing.T) {
	assert.Equal(t, "1\n|-- L: 2\n|   `-- L: 4\n`-- R: 3", makeTree(4).Draw())
}

func TestTreeRemove(t *testing.T) {
	tree := makeTree(7)
	assert.True(t, tree.Remove(2)) // на место 2 встаёт последний узел 7
	assert.Equal(t, "1 7 3 4 5 6", tree.LevelOrder())
	assert.True(t, tree.Remove(6)) // удаление последнего узла (левый ребёнок)
	assert.Equal(t, "1 7 3 4 5", tree.LevelOrder())
	assert.False(t, tree.Remove(42))
	tree.Insert(8) // новый узел встаёт на освободившееся место
	assert.Equal(t, "1 7 3 4 5 8", tree.LevelOrder())
	for _, value := range []int{1, 8, 7, 3, 5, 4} {
		require.True(t, tree.Remove(value))
	}
	assert.Equal(t, 0, tree.Size())
	tree.Insert(9)
	assert.Equal(t, "9", tree.LevelOrder())
}

func TestTreeFiles(t *testing.T) {
	dir := t.TempDir()
	tree := NewCompleteBinaryTree()
	for _, value := range []int{10, -5, 0, 7} {
		tree.Insert(value)
	}
	require.NoError(t, tree.SaveBinary(filepath.Join(dir, "t.bin")))
	require.NoError(t, tree.SaveText(filepath.Join(dir, "t.txt")))

	fromBinary := NewCompleteBinaryTree()
	require.NoError(t, fromBinary.LoadBinary(filepath.Join(dir, "t.bin")))
	assert.Equal(t, tree.Draw(), fromBinary.Draw()) // форма дерева та же
	fromText := NewCompleteBinaryTree()
	require.NoError(t, fromText.LoadText(filepath.Join(dir, "t.txt")))
	assert.Equal(t, "10 -5 0 7", fromText.LevelOrder())

	bad := filepath.Join(dir, "bad.txt")
	require.NoError(t, os.WriteFile(bad, []byte("1\nне число\n"), 0o644))
	assert.ErrorIs(t, fromText.LoadText(bad), ErrBadFile)
	assert.Error(t, fromText.LoadBinary(filepath.Join(dir, "missing")))
	fromText.Clear()
	assert.Equal(t, 0, fromText.Size())
}
