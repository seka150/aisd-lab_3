
export module linked_list;

import node;
import std;

export template <typename T>
class LinkedList
{
private:
    Node<T> *head;
    Node<T> *tail;
    int list_size;

public:
    LinkedList()
        : head(nullptr), tail(nullptr), list_size(0)
    {
    }

    LinkedList(const LinkedList &other)
        : head(nullptr), tail(nullptr), list_size(0)
    {
        Node<T> *current = other.head;

        while (current != nullptr)
        {
            push_tail(current->value);
            current = current->next;
        }
    }

    explicit LinkedList(int count, int min_value, int max_value)
        : head(nullptr), tail(nullptr), list_size(0)
    {
        if (count < 0 || min_value > max_value)
        {
            throw std::invalid_argument("Invalid random list parameters");
        }

        std::random_device device;
        std::mt19937 generator(device());
        std::uniform_int_distribution<int> distribution(min_value, max_value);

        for (int i = 0; i < count; ++i)
        {
            push_tail(distribution(generator));
        }
    }

    int size() const
    {
        return list_size;
    }

    Node<T> *get_head()
    {
        return head;
    }

    const Node<T> *get_head() const
    {
        return head;
    }

    LinkedList &operator=(const LinkedList &other)
    {
        if (this == &other)
        {
            return *this;
        }

        while (head != nullptr)
        {
            pop_heads();
        }

        Node<T> *current = other.head;

        while (current != nullptr)
        {
            push_tail(current->value);
            current = current->next;
        }

        return *this;
    }

    ~LinkedList()
    {
        Node<T> *current = head;

        while (current != nullptr)
        {
            Node<T> *next_node = current->next;
            delete current;
            current = next_node;
        }
    }

    void push_tail(const T &value)
    {
        Node<T> *new_node = new Node<T>(value);

        if (head == nullptr)
        {
            head = new_node;
            tail = new_node;
        }
        else
        {
            new_node->prev = tail;
            tail->next = new_node;
            tail = new_node;
        }

        ++list_size;
    }

    void push_head(const T &value)
    {
        Node<T> *new_node = new Node<T>(value);

        if (head == nullptr)
        {
            head = new_node;
            tail = new_node;
        }
        else
        {
            new_node->next = head;
            head->prev = new_node;
            head = new_node;
        }

        ++list_size;
    }

    void insert_after(Node<T> *position, const T &value)
    {
        if (position == nullptr)
        {
            push_head(value);
            return;
        }

        Node<T> *new_node = new Node<T>(value);

        new_node->prev = position;
        new_node->next = position->next;

        if (position->next != nullptr)
        {
            position->next->prev = new_node;
        }
        else
        {
            tail = new_node;
        }

        position->next = new_node;
        ++list_size;
    }

    void insert(int index, const T &value)
    {
        if (index < 0 || index > list_size)
        {
            throw std::out_of_range("Index out of range");
        }

        if (index == 0)
        {
            push_head(value);
            return;
        }

        if (index == list_size)
        {
            push_tail(value);
            return;
        }

        Node<T> *current = head;

        for (int i = 0; i < index; ++i)
        {
            current = current->next;
        }

        insert_after(current->prev, value);
    }

    void pop_heads()
    {
        if (head == nullptr)
        {
            throw std::out_of_range("List is empty");
        }

        Node<T> *temp = head;
        head = head->next;

        if (head != nullptr)
        {
            head->prev = nullptr;
        }
        else
        {
            tail = nullptr;
        }

        delete temp;
        --list_size;
    }

    void pop_tails()
    {
        if (tail == nullptr)
        {
            throw std::out_of_range("List is empty");
        }

        Node<T> *temp = tail;
        tail = tail->prev;

        if (tail != nullptr)
        {
            tail->next = nullptr;
        }
        else
        {
            head = nullptr;
        }

        delete temp;
        --list_size;
    }

    void push_tail(const LinkedList &other)
    {
        if (this == &other)
        {
            LinkedList copy(other);
            push_tail(copy);
            return;
        }

        Node<T> *current = other.head;

        while (current != nullptr)
        {
            push_tail(current->value);
            current = current->next;
        }
    }

    void push_head(const LinkedList &other)
    {
        if (this == &other)
        {
            LinkedList copy(other);
            push_head(copy);
            return;
        }

        Node<T> *current = other.tail;

        while (current != nullptr)
        {
            push_head(current->value);
            current = current->prev;
        }
    }

    void delete_node(const T &value)
    {
        Node<T> *current = head;
        bool found = false;

        while (current != nullptr)
        {
            Node<T> *next_node = current->next;

            if (current->value == value)
            {
                found = true;

                if (current == head)
                {
                    pop_heads();
                }
                else if (current == tail)
                {
                    pop_tails();
                }
                else
                {
                    current->prev->next = current->next;
                    current->next->prev = current->prev;

                    delete current;
                    --list_size;
                }
            }

            current = next_node;
        }

        if (!found)
        {
            throw std::out_of_range("Element not found");
        }
    }

    T &operator[](int index)
    {
        if (index < 0 || index >= list_size)
        {
            throw std::out_of_range("Index out of range");
        }

        Node<T> *current = head;

        for (int i = 0; i < index; ++i)
        {
            current = current->next;
        }

        return current->value;
    }

    const T &operator[](int index) const
    {
        if (index < 0 || index >= list_size)
        {
            throw std::out_of_range("Index out of range");
        }

        const Node<T> *current = head;

        for (int i = 0; i < index; ++i)
        {
            current = current->next;
        }

        return current->value;
    }

    void reverse()
    {
        Node<T> *current = head;

        while (current != nullptr)
        {
            std::swap(current->prev, current->next);
            current = current->prev;
        }

        std::swap(head, tail);
    }
};

export template <typename T>
std::ostream &operator<<(std::ostream &out, const LinkedList<T> &list)
{
    for (int i = 0; i < list.size(); ++i)
    {
        out << list[i] << " ";
    }

    return out;
}
