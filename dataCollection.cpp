//
// Created by Nick on 16.11.2025.
//

#include <iostream>
#include <fstream>
#include <random>
#include <cmath>
#include <vector>

struct Circle {
    double x, y, r;

    Circle(double x, double y, double r) : x(x), y(y), r(r) {}

    bool contains(double px, double py) const {
        double dx = px - x;
        double dy = py - y;
        return dx * dx + dy * dy <= r * r;
    }
};

class MonteCarloAreaEstimator {
private:
    std::random_device rd;
    std::mt19937 gen;

public:
    MonteCarloAreaEstimator() : gen(rd()) {}

    double estimateArea(const std::vector<Circle>& circles,
                       double min_x, double max_x,
                       double min_y, double max_y,
                       int num_points) {
        std::uniform_real_distribution<double> dist_x(min_x, max_x);
        std::uniform_real_distribution<double> dist_y(min_y, max_y);

        int points_inside = 0;

        for (int i = 0; i < num_points; ++i) {
            double px = dist_x(gen);
            double py = dist_y(gen);

            bool in_all_circles = true;
            for (const auto& circle : circles) {
                if (!circle.contains(px, py)) {
                    in_all_circles = false;
                    break;
                }
            }

            if (in_all_circles) {
                ++points_inside;
            }
        }

        double bounding_area = (max_x - min_x) * (max_y - min_y);
        return bounding_area * points_inside / num_points;
    }
};

int main() {
    std::ofstream data_file("monte_carlo_data.txt");
    data_file << "N Wide_Area Narrow_Area Wide_Error Narrow_Error\n";

    std::vector<Circle> circles = {
        Circle(1.0, 1.0, 1.0),
        Circle(1.5, 2.0, std::sqrt(5.0)/2.0),
        Circle(2.0, 1.5, std::sqrt(5.0)/2.0)
    };

    MonteCarloAreaEstimator estimator;

    double wide_min_x = 0.0, wide_max_x = 3.0;
    double wide_min_y = 0.0, wide_max_y = 3.0;

    double narrow_min_x = 1.0, narrow_max_x = 2.0;
    double narrow_min_y = 1.0;
    double narrow_max_y = 2.0;

    double exact_area = 0.25 * M_PI + 1.25 * std::asin(0.8) - 1.0;

    for (int n = 100; n <= 100000; n += 500) {
        double wide_area = estimator.estimateArea(circles,
            wide_min_x, wide_max_x, wide_min_y, wide_max_y, n);

        double narrow_area = estimator.estimateArea(circles,
            narrow_min_x, narrow_max_x, narrow_min_y, narrow_max_y, n);

        double wide_error = std::abs(wide_area - exact_area) / exact_area;
        double narrow_error = std::abs(narrow_area - exact_area) / exact_area;

        data_file << n << " " << wide_area << " " << narrow_area << " "
                  << wide_error << " " << narrow_error << "\n";
    }

    data_file.close();
    return 0;
}
