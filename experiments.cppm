export module experiments;

import std;
import stats;
import insertion_sort;
import shaker_sort;
import natural_merge_sort;

export struct experiment_result
{
    std::size_t array_size;
    std::string input_type;
    std::string algorithm;
    double average_comparisons;
    double average_copies;
    int experiment_count;
};

void add_results(
    std::vector<experiment_result> &results,
    const std::vector<int> &original,
    const std::string &input_type,
    int experiment_count,
    double count)
{
    std::vector<int> insertion_values = original;
    std::vector<int> shaker_values = original;
    std::vector<int> merge_values = original;

    const stats insertion_result = insertion_sort(insertion_values);
    const stats shaker_result = shaker_sort(shaker_values);
    const stats merge_result = natural_merge_sort(merge_values);

    results.push_back({original.size(),
                       input_type,
                       "Insertion Sort",
                       static_cast<double>(insertion_result.comparison_count) / count,
                       static_cast<double>(insertion_result.copy_count) / count,
                       experiment_count});

    results.push_back({original.size(),
                       input_type,
                       "Shaker Sort",
                       static_cast<double>(shaker_result.comparison_count) / count,
                       static_cast<double>(shaker_result.copy_count) / count,
                       experiment_count});

    results.push_back({original.size(),
                       input_type,
                       "Natural Merge Sort",
                       static_cast<double>(merge_result.comparison_count) / count,
                       static_cast<double>(merge_result.copy_count) / count,
                       experiment_count});
}

export std::vector<experiment_result> run_experiments()
{
    const std::vector<std::size_t> sizes = {
        1000, 2000, 3000, 4000, 5000,
        6000, 7000, 8000, 9000, 10000,
        25000, 50000};

    constexpr int experiment_count = 100;

    std::vector<experiment_result> results;

    std::mt19937 generator(42);
    std::uniform_int_distribution<int> distribution(-100000, 100000);

    for (const std::size_t size : sizes)
    {
        std::size_t insertion_comparisons = 0;
        std::size_t insertion_copies = 0;

        std::size_t shaker_comparisons = 0;
        std::size_t shaker_copies = 0;

        std::size_t merge_comparisons = 0;
        std::size_t merge_copies = 0;

        for (int experiment = 0; experiment < experiment_count; ++experiment)
        {
            std::vector<int> original(size);

            for (int &value : original)
            {
                value = distribution(generator);
            }

            std::vector<int> insertion_values = original;
            std::vector<int> shaker_values = original;
            std::vector<int> merge_values = original;

            const stats insertion_result = insertion_sort(insertion_values);
            const stats shaker_result = shaker_sort(shaker_values);
            const stats merge_result = natural_merge_sort(merge_values);

            insertion_comparisons += insertion_result.comparison_count;
            insertion_copies += insertion_result.copy_count;

            shaker_comparisons += shaker_result.comparison_count;
            shaker_copies += shaker_result.copy_count;

            merge_comparisons += merge_result.comparison_count;
            merge_copies += merge_result.copy_count;
        }

        const double count = static_cast<double>(experiment_count);

        results.push_back({size,
                           "Random",
                           "Insertion Sort",
                           static_cast<double>(insertion_comparisons) / count,
                           static_cast<double>(insertion_copies) / count,
                           experiment_count});

        results.push_back({size,
                           "Random",
                           "Shaker Sort",
                           static_cast<double>(shaker_comparisons) / count,
                           static_cast<double>(shaker_copies) / count,
                           experiment_count});

        results.push_back({size,
                           "Random",
                           "Natural Merge Sort",
                           static_cast<double>(merge_comparisons) / count,
                           static_cast<double>(merge_copies) / count,
                           experiment_count});

        std::vector<int> sorted_values(size);

        for (std::size_t i = 0; i < size; ++i)
        {
            sorted_values[i] = static_cast<int>(i);
        }

        add_results(
            results,
            sorted_values,
            "Sorted",
            1,
            1.0);

        std::vector<int> reversed_values(size);

        for (std::size_t i = 0; i < size; ++i)
        {
            reversed_values[i] = static_cast<int>(size - i - 1);
        }

        add_results(
            results,
            reversed_values,
            "Reversed",
            1,
            1.0);
    }

    return results;
}

export void save_experiment_results(
    const std::vector<experiment_result> &results,
    const std::string &filename)
{
    std::ofstream file(filename);

    if (!file.is_open())
    {
        throw std::runtime_error("Cannot open results file");
    }

    file << "array_size,input_type,algorithm,"
         << "average_comparisons,average_copies,experiment_count\n";

    for (const experiment_result &result : results)
    {
        file << result.array_size << ","
             << result.input_type << ","
             << result.algorithm << ","
             << result.average_comparisons << ","
             << result.average_copies << ","
             << result.experiment_count << "\n";
    }
}
