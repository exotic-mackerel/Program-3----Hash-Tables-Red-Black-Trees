// HashMap.tpp -- implementation of HashMap<V>. Included at the end of HashMap.h.
//
// Name: Markelle Angelo Castro
// SDSU ID: 133550388
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation.

template <class V>
HashMap<V>::HashMap() : HashMap(DEFAULT_BUCKETS) {}

template <class V>
HashMap<V>::HashMap(std::size_t initialBuckets) { // Constructor
    // TODO
    // Utilizes names from header file's private fields.
    buckets_.assign(initialBuckets, nullptr); // Creates the body of the hash map.
    size_ = 0; //size of hash map.
}

template <class V>
HashMap<V>::~HashMap() { // Deconstructor
    // TODO
    // Goes through each item in the hash map
    for (int i = 0; i < buckets_.size(); i++)
    {
        Node* currentNode = buckets_[i];

        while (currentNode != nullptr)
        {
            // Points to the current node's next node, deletes the current node, then advances to the next node.
            Node* nextNode = currentNode->next;
            delete currentNode;
            currentNode = nextNode;
        }
        buckets_[i] = nullptr; //
    }
    size_ = 0; // Makes the size zero
}

template <class V>
bool HashMap<V>::put(const std::string& key, const V& value) {
    // TODO
    int index = hashString(key) % buckets_.size(); // Creates the index at which the key is stored in

    // If the key being used already exists, the function will replace the value at that key.
    Node* currentNode = buckets_[index];
    while (currentNode != nullptr)
    {
        if (currentNode->key == key)
        {
            currentNode->value = value;
            return false;
        }
        currentNode = currentNode->next;
    }

    // Checks if new data will make load factor > 2.0. If so, resize
    // if the new size is twice as big or bigger than buckets_.size(), then load factor will be at least 2.0
    if (size_ + 1 > 2 * buckets_.size())
    {
        rehash(buckets_.size() * 2);
        index = hashString(key) % buckets_.size();
    }

    // Inserting the new key
    Node* newValue = new Node{key, value, buckets_[index]};
    buckets_[index] = newValue;
    ++size_;

    return true;
}

template <class V>
std::optional<V> HashMap<V>::get(const std::string& key) const {
    // TODO
    int index = hashString(key) % buckets_.size();

    Node* currentNode = buckets_[index];
    while (currentNode != nullptr)
    {
        if (currentNode->key == key)
        {
            return currentNode->value;
        }

        currentNode = currentNode->next;
    }

    return std::nullopt;
}

template <class V>
bool HashMap<V>::contains(const std::string& key) const {
    // TODO
    int index = hashString(key) % buckets_.size();

    Node* currentNode = buckets_[index];
    while (currentNode != nullptr)
    {
        if (currentNode->key == key)
        {
            return true;
        }
    }

    return false;
}

template <class V>
bool HashMap<V>::remove(const std::string& key) {
    // TODO
    int index = hashString(key) % buckets_.size();

    Node* currentNode = buckets_[index];
    Node* lastNode = nullptr;
    while (currentNode != nullptr)
    {
        if (currentNode->key == key)
        {
            if (lastNode == nullptr)
            {
                buckets_[index] = currentNode->next;
            }
            else
            {
                lastNode->next = currentNode->next;
            }

            delete currentNode;
            --size_;
            return true;
        }

        lastNode = currentNode;
        currentNode = currentNode->next;
    }

    return false;
}

template <class V>
std::size_t HashMap<V>::size() const {
    return size_;
}

template <class V>
bool HashMap<V>::empty() const {
    return size_ == 0;
}

template <class V>
std::size_t HashMap<V>::bucketCount() const {
    return buckets_.size();
}

template <class V>
double HashMap<V>::loadFactor() const {
    // TODO
    // Slightly longer program as casting in the expression yielded an error
    double tempSize = static_cast<double>(size_);
    double tempBucketSize = static_cast<double>(buckets_.size());

    // Load factor is the amount of space taken up in the table
    // So storedData / totalSpace = loadFactor%
    double loadFactor = tempSize / tempBucketSize;
    return loadFactor;
}

template <class V>
std::size_t HashMap<V>::longestChain() const {
    // TODO
    std::size_t longestChain = 0;

    int count;
    for (int i = 0; i < buckets_.size(); i++)
    {
        count = 0;

        Node* currentNode = buckets_[i];
        while (currentNode != nullptr)
        {
            count++;
        }

        if (count > longestChain)
        {
            longestChain = count;
        }
    }

    return longestChain;
}

template <class V>
std::size_t HashMap<V>::hashString(const std::string& s) {
    // TODO: design your own hash function. Do not call std::hash.
    // Justify your choice in your report.
    std::size_t hash = 241; //random prime number
    for (int i = 0; i < s.length(); i++)
    {
        char c = s[i];
        hash = hash * 29 + c; //first prime number after 26 (number of letters in alphabet)
    }

    return hash;
}

template <class V>
void HashMap<V>::rehash(std::size_t newBucketCount) {
    // TODO
    if (newBucketCount < 1)
    {
        newBucketCount = 1;
    }

    std::vector<Node*> newBuckets_(newBucketCount, nullptr);

    for (int i = 0; i < buckets_.size(); i++)
    {
        Node* currentNode = buckets_[i];

        while (currentNode != nullptr)
        {
            Node* nextNode = currentNode->next;
            int index = hashString(currentNode->key) % newBucketCount;
            currentNode->next = newBuckets_[index];
            newBuckets_[index] = currentNode;
            currentNode = nextNode;
        }
    }
    buckets_ = newBuckets_;
}
