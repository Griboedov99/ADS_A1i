#include <iostream>
#include <random>

struct Circle {
    double x;
    double y;
    double r;
};

bool is_point_in_circle(double px, double py, const Circle& circle) {
    double dx = px - circle.x;
    double dy = py - circle.y;
    return dx * dx + dy * dy <= circle.r * circle.r;
}

bool is_point_in_all_circles(double px, double py,
                            const Circle& c1, const Circle& c2, const Circle& c3) {
    return is_point_in_circle(px, py, c1) &&
           is_point_in_circle(px, py, c2) &&
           is_point_in_circle(px, py, c3);
}

int main() {
    Circle c1, c2, c3;

    std::cin >> c1.x >> c1.y >> c1.r;
    std::cin >> c2.x >> c2.y >> c2.r;
    std::cin >> c3.x >> c3.y >> c3.r;

    double min_x = std::min(std::min(c1.x - c1.r, c2.x - c2.r), c3.x - c3.r);
    double max_x = std::max(std::max(c1.x + c1.r, c2.x + c2.r), c3.x + c3.r);
    double min_y = std::min(std::min(c1.y - c1.r, c2.y - c2.r), c3.y - c3.r);
    double max_y = std::max(std::max(c1.y + c1.r, c2.y + c2.r), c3.y + c3.r);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dist_x(min_x, max_x);
    std::uniform_real_distribution<double> dist_y(min_y, max_y);

    const int total_points = 1000000;
    int points_inside = 0;

    for (int i = 0; i < total_points; ++i) {
        double px = dist_x(gen);
        double py = dist_y(gen);

        if (is_point_in_all_circles(px, py, c1, c2, c3)) {
            points_inside++;
        }
    }

    double bounding_area = (max_x - min_x) * (max_y - min_y);
    double intersection_area = bounding_area * points_inside / total_points;

    std::cout.precision(20);
    std::cout << intersection_area << std::endl;

    return 0;
}
