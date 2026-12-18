import std;
import stats;
import insertion_sort;
import shaker_sort;
import natural_merge_sort;
import experiments;

void print_result(
    const std::string &name,
    const std::vector<int> &numbers,
    const stats &result)
{
    std::cout << name << ": ";

    for (const int number : numbers)
    {
        std::cout << number << " ";
    }

    std::cout << "\nComparisons: "
              << result.comparison_count;

    std::cout << "\nCopies: "
              << result.copy_count << "\n\n";
}

int main()
{
    try
    {
        const std::vector<int> original = {6, 5, 4, 3, 2, 1};

        std::cout << "Original: ";

        for (const int number : original)
        {
            std::cout << number << " ";
        }

        std::cout << "\n\n";

        std::vector<int> insertion_values = original;
        std::vector<int> shaker_values = original;
        std::vector<int> merge_values = original;

        const stats insertion_result =
            insertion_sort(insertion_values);

        const stats shaker_result =
            shaker_sort(shaker_values);

        const stats merge_result =
            natural_merge_sort(merge_values);

        print_result(
            "Insertion Sort",
            insertion_values,
            insertion_result);

        print_result(
            "Shaker Sort",
            shaker_values,
            shaker_result);

        print_result(
            "Natural Merge Sort",
            merge_values,
            merge_result);

        std::cout << "Starting experiments...\n";

        const std::vector<experiment_result> results =
            run_experiments();

        save_experiment_results(
            results,
            "experiment_results.csv");

        std::cout << "Experiments completed.\n";
        std::cout << "Results saved to experiment_results.csv\n";
    }
    catch (const std::exception &error)
    {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }

    return 0;
}
