export module node;

export template <typename T>
struct Node
{
    T value;
    Node<T> *prev;
    Node<T> *next;

    explicit Node(const T &value)
        : value(value), prev(nullptr), next(nullptr)
    {
    }
};
