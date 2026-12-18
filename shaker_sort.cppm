export module shaker_sort;

import std;
import stats;

export stats shaker_sort(std::vector<int> &values)
{
    stats result;

    if (values.size() < 2)
    {
        return result;
    }

    std::size_t left = 0;
    std::size_t right = values.size() - 1;

    while (left < right)
    {
        bool swapped = false;

        for (std::size_t i = left; i < right; ++i)
        {
            ++result.comparison_count;

            if (values[i] > values[i + 1])
            {
                const int temp = values[i];
                values[i] = values[i + 1];
                values[i + 1] = temp;

                result.copy_count += 3;
                swapped = true;
            }
        }

        --right;

        if (!swapped)
        {
            break;
        }

        swapped = false;

        for (std::size_t i = right; i > left; --i)
        {
            ++result.comparison_count;

            if (values[i - 1] > values[i])
            {
                const int temp = values[i - 1];
                values[i - 1] = values[i];
                values[i] = temp;

                result.copy_count += 3;
                swapped = true;
            }
        }

        ++left;

        if (!swapped)
        {
            break;
        }
    }

    return result;
}
