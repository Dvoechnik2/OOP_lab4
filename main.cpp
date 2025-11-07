#include <iostream>
#include <memory>
#include <limits>
#include "figure_array.h"
#include "square.h"
#include "rectangle.h"
#include "trapezoid.h"


using FigureT = Figure<double>;
using PointT = Point<double>;
using FigurePtr = std::shared_ptr<FigureT>;
using FiguresArray = Array<FigurePtr>;

void print_menu() {
    std::cout << "\n--- Menu (Variant 34) ---\n";
    std::cout << "1. Add figure (1-Square, 2-Rectangle, 3-Trapezoid)\n";
    std::cout << "2. Display all figures\n";
    std::cout << "3. Display centers and areas\n";
    std::cout << "4. Calculate total area\n";
    std::cout << "5. Remove figure\n";
    std::cout << "0. Exit\n";
    std::cout << "Enter command: ";
}

void add_figure(FiguresArray& figures) {
    int type;
    std::cout << "Choose figure type (1-Square, 2-Rectangle, 3-Trapezoid): ";
    std::cin >> type;

    FigurePtr new_figure = nullptr;
    try {
        if (type == 1) {
            new_figure = std::make_shared<Square<double>>();
            std::cout << "Enter 4 vertices (x1 y1 ... x4 y4): ";
        } else if (type == 2) {
            new_figure = std::make_shared<Rectangle<double>>();
            std::cout << "Enter 4 vertices (x1 y1 ... x4 y4): ";
        } else if (type == 3) {
            new_figure = std::make_shared<Trapezoid<double>>();
            std::cout << "Enter 4 vertices (x1 y1 ... x4 y4): ";
        } else {
            std::cout << "Error: invalid figure type.\n";
            return;
        }

        std::cin >> *new_figure; // Используем operator>> (Figure&)
        if(std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            throw std::runtime_error("Invalid vertex input.");
        }
        figures.add(std::move(new_figure)); //  Сохранение в массив
        std::cout << "Figure added.\n";

    } catch (const std::bad_alloc& e) {
        std::cerr << "Memory allocation error: " << e.what() << std::endl;
        // shared_ptr сам очистит память, 'delete' не нужен
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

void display_all(const FiguresArray& figures) {
    if (figures.size() == 0) {
        std::cout << "No figures.\n";
        return;
    }
    for (size_t i = 0; i < figures.size(); ++i) {
        std::cout << "Figure " << i + 1 << ": " << *figures[i] << std::endl;
    }
}

void display_details(const FiguresArray& figures) {
    if (figures.size() == 0) {
        std::cout << "No figures.\n";
        return;
    }
    for (size_t i = 0; i < figures.size(); ++i) {
        std::cout << "--- Figure " << i + 1 << " (" << *figures[i] << ") ---\n";
        std::cout << "  Geometric center: " << figures[i]->geometricCenter() << std::endl;
        std::cout << "  Area: " << static_cast<double>(*figures[i]) << std::endl; // [cite: 35]
    }
}

void calculate_total_area(const FiguresArray& figures) {
    double total_area = 0.0;
    for (size_t i = 0; i < figures.size(); ++i) {
        total_area += static_cast<double>(*figures[i]);
    }
    std::cout << "Total area: " << total_area << std::endl;
}

void delete_figure(FiguresArray& figures) {
    if (figures.size() == 0) {
        std::cout << "Figure array is empty.\n";
        return;
    }
    size_t index;
    std::cout << "Enter index to remove (1 to " << figures.size() << "): ";
    std::cin >> index;

    if (std::cin.fail() || index < 1 || index > figures.size()) {
        std::cout << "Invalid index.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    try {
        figures.remove(index - 1);
        std::cout << "Figure " << index << " removed.\n";
    } catch (const std::out_of_range& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
}


int main() {
    FiguresArray figures;
    int choice;

    do {
        print_menu();
        std::cin >> choice;

        if(std::cin.fail()) {
            std::cout << "Invalid input.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: add_figure(figures); break;
            case 2: display_all(figures); break;
            case 3: display_details(figures); break;
            case 4: calculate_total_area(figures); break;
            case 5: delete_figure(figures); break;
            case 0: std::cout << "Exiting...\n"; break;
            default: std::cout << "Invalid command.\n";
        }
    } while (choice != 0);
    return 0;
}