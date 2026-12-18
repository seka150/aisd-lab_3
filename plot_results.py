
import csv
import os

import matplotlib.pyplot as plt


def read_results(filename):
    results = []

    with open(filename, "r", encoding="utf-8") as file:
        reader = csv.DictReader(file)

        for row in reader:
            results.append({
                "array_size": int(row["array_size"]),
                "input_type": row["input_type"],
                "algorithm": row["algorithm"],
                "comparisons": float(row["average_comparisons"]),
                "copies": float(row["average_copies"])
            })

    return results


def create_graph(results, algorithm, metric, output_folder):
    input_types = ["Random", "Sorted", "Reversed"]

    plt.figure(figsize=(10, 6))

    for input_type in input_types:
        selected = [
            row for row in results
            if row["algorithm"] == algorithm
            and row["input_type"] == input_type
        ]

        selected.sort(key=lambda row: row["array_size"])

        sizes = [row["array_size"] for row in selected]
        values = [row[metric] for row in selected]

        plt.plot(
            sizes,
            values,
            marker="o",
            label=input_type
        )

    metric_name = (
        "Number of comparisons"
        if metric == "comparisons"
        else "Number of copies"
    )

    plt.title(f"{algorithm} - {metric_name}")
    plt.xlabel("Array size")
    plt.ylabel(metric_name)
    plt.grid(True)
    plt.legend()

    if metric == "comparisons":
        plt.yscale("log")
    else:
        plt.yscale("symlog", linthresh=1)

    filename = (
        algorithm.lower().replace(" ", "_")
        + "_"
        + metric
        + ".png"
    )

    plt.tight_layout()
    plt.savefig(os.path.join(output_folder, filename), dpi=300)
    plt.close()


def main():
    results = read_results("experiment_results.csv")

    output_folder = "graphs"
    os.makedirs(output_folder, exist_ok=True)

    algorithms = [
        "Insertion Sort",
        "Shaker Sort",
        "Natural Merge Sort"
    ]

    metrics = ["comparisons", "copies"]

    for algorithm in algorithms:
        for metric in metrics:
            create_graph(
                results,
                algorithm,
                metric,
                output_folder
            )

    print("Graphs created successfully.")
    print("Saved in the graphs folder.")


if __name__ == "__main__":
    main()
