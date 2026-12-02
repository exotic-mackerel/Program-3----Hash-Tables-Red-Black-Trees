// TreeMap.tpp -- implementation of TreeMap<K, V>. Included at the end of TreeMap.h.
//
// Name: Markelle Angelo Castro
// SDSU ID: 133550388
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation. Most of these are easiest to
// write with recursive private helpers that you declare in TreeMap.h.

#include <memory>
#include <stdexcept>

// private helpers

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::insert(Node* currentNode, const K& key, const V& value, bool& checkInsert)
{
    if (currentNode == nullptr)
    {
        checkInsert = true;
        return new Node{key, value, Color::Red, nullptr, nullptr};
    }

    if (key < currentNode->key)
    {
        h->left = insert(currentNode->left, key, value, checkInsert);
    } else if (currentNode->key < key)
    {
        h->right = insert(currentNode->right, key, value, checkInsert);
    } else
    {
        currentNode->value = value;
        return currentNode;
    }

    if (!checkInsert)
    {
        return currentNode;
    }

    if (isRed(currentNode->right) && !isRed(currentNode->right))
    {
        currentNode = rotateLeft(currentNode);
    }

    if (isRed(currentNode->left) && isRed(currentNode->left->left))
    {
        currentNode = rotateRight(currentNode);
    }

    if (isRed(currentNode->left) && isRed(currentNode->right))
    {
        flipColors(currentNode);
    }

    return currentNode;
}

template <std::totally_ordered K, class V>
void TreeMap<K, V>::destroy(Node* currentNode)
{
    if (currentNode == nullptr)
    {
        return;
    }
    destroy(currentNode->left);
    destroy(currentNode->right);
    delete currentNode;
}

template <std::totally_ordered K, class V>
int TreeMap<K, V>::heightOf(const Node* currentNode)
{
    if (currentNode == nullptr)
    {
        return -1;
    }

    int leftSide = heightOf(currentNode->left);
    int rightSide = heightOf(currentNode->right);

    int height = 1;
    if (leftSide > rightSide)
    {
        height = leftSide;
    } else
    {
        height = rightSide;
    }

    return height;
}

template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node* TreeMap<K, V>::rotateLeft(Node* currentNode)
{
    Node* rightChild = currentNode->right;
    currentNode->right = rightChild->left;
    rightChild->left = currentNode;
    rightChild->color = currentNode->color;
    currentNode->color = Color::Red;

    return rightChild;
}

template <std::totally_ordered K, class V>
typename Tree<K, V>::Node* TreeMap<K, V>::rotateRight(Node* currentNode)
{
    Node* leftChild = currentNode->left;
    currentNode->left = leftChild->right;
    leftChild->right = currentNode;
    leftChild->color = currentNode->color;
    currentNode->color = Color::Red;

    return leftChild;
}

template <std::totally_ordered K, class V>
void TreeMap<K, V>::flipColors(Node* currentNode)
{
    currentNode->color = Color::Red;
    currentNode->left->color = Color::Black;
    currentNode->right->color = Color::Black;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::isRed(const Node* currentNode)
{
    return currentNode != nullptr && currentNode->color == Color::Red;
}

template <std::totally_ordered K, class V>
void TreeMap<K, V>::collectKeys(const Node* currentNode, std::vector<K>& keys) const
{
    if (currentNode == nullptr)
    {
        return;
    }

    collectKeys(currentNode->left, keys);
    keys.push_back(currentNode->key);
    collectKeys(currentNode->right, keys);
}

// public functions

template <std::totally_ordered K, class V>
TreeMap<K, V>::~TreeMap() {
    //
    destroy(root_);
    root_ = nullptr;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::put(const K& key, const V& value) {
    //
    bool checkInsert = false;
    root_ = insert(root_, key, value, inserted);

    (void)key; (void)value;
    return false;
}

template <std::totally_ordered K, class V>
std::optional<V> TreeMap<K, V>::get(const K& key) const {
    // TODO
    (void)key;
    return std::nullopt;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::contains(const K& key) const {
    // TODO
    (void)key;
    return false;
}

template <std::totally_ordered K, class V>
std::size_t TreeMap<K, V>::size() const {
    return size_;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::empty() const {
    return size_ == 0;
}

template <std::totally_ordered K, class V>
int TreeMap<K, V>::height() const {
    // TODO
    return -1;
}

template <std::totally_ordered K, class V>
std::optional<K> TreeMap<K, V>::floorKey(const K& key) const {
    // TODO
    (void)key;
    return std::nullopt;
}

template <std::totally_ordered K, class V>
std::vector<K> TreeMap<K, V>::keys() const {
    // TODO
    return {};
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::remove(const K& key) {
    // EXTRA CREDIT. Leave this stub unchanged if you do not attempt it.
    (void)key;
    throw std::logic_error("TreeMap::remove not implemented");
}
