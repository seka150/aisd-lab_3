export module natural_merge_sort;

import std;
import stats;

export stats natural_merge_sort(std::vector<int> &values)
{
    stats result;

    if (values.size() < 2)
    {
        return result;
    }

    std::vector<int> buffer(values.size());

    while (true)
    {
        std::size_t series_count = 0;
        std::size_t index = 0;

        while (index < values.size())
        {
            ++series_count;

            std::size_t end = index + 1;

            while (end < values.size())
            {
                ++result.comparison_count;

                if (values[end - 1] > values[end])
                {
                    break;
                }

                ++end;
            }

            index = end;
        }

        if (series_count <= 1)
        {
            break;
        }

        std::size_t read = 0;
        std::size_t write = 0;

        while (read < values.size())
        {
            std::size_t first_begin = read;
            std::size_t first_end = first_begin + 1;

            while (first_end < values.size())
            {
                ++result.comparison_count;

                if (values[first_end - 1] > values[first_end])
                {
                    break;
                }

                ++first_end;
            }

            read = first_end;

            if (read == values.size())
            {
                while (first_begin < first_end)
                {
                    buffer[write] = values[first_begin];
                    ++result.copy_count;
                    ++write;
                    ++first_begin;
                }

                break;
            }

            const std::size_t second_begin = read;
            std::size_t second_end = second_begin + 1;

            while (second_end < values.size())
            {
                ++result.comparison_count;

                if (values[second_end - 1] > values[second_end])
                {
                    break;
                }

                ++second_end;
            }

            read = second_end;

            std::size_t left = first_begin;
            std::size_t right = second_begin;

            while (left < first_end && right < second_end)
            {
                ++result.comparison_count;

                if (values[left] <= values[right])
                {
                    buffer[write] = values[left];
                    ++left;
                }
                else
                {
                    buffer[write] = values[right];
                    ++right;
                }

                ++result.copy_count;
                ++write;
            }

            while (left < first_end)
            {
                buffer[write] = values[left];
                ++result.copy_count;
                ++write;
                ++left;
            }

            while (right < second_end)
            {
                buffer[write] = values[right];
                ++result.copy_count;
                ++write;
                ++right;
            }
        }

        for (std::size_t i = 0; i < values.size(); ++i)
        {
            values[i] = buffer[i];
            ++result.copy_count;
        }
    }

    return result;
}
