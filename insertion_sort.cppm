export module insertion_sort;

import std;
import stats;
import linked_list;
import node;

export stats insertion_sort(std::vector<int> &values)
{
    stats result;
    LinkedList<int> sorted_list;

    for (const int value : values)
    {
        Node<int> *current = sorted_list.get_head();
        int position = 0;

        while (current != nullptr)
        {
            ++result.comparison_count;

            if (current->value >= value)
            {
                break;
            }

            current = current->next;
            ++position;
        }

        sorted_list.insert(position, value);
        ++result.copy_count;
    }

    Node<int> *current = sorted_list.get_head();
    std::size_t index = 0;

    while (current != nullptr)
    {
        values[index] = current->value;
        ++result.copy_count;
        ++index;
        current = current->next;
    }

    return result;
}
